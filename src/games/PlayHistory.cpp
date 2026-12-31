#include "PlayHistory.h"

#include <Arduino.h>
#include <HalStorage.h>
#include <Logging.h>

#include "sync/ReadingSessionLog.h"

namespace {
constexpr char PATH[] = "/.crosspoint/play_history.bin";
constexpr char TEMP_PATH[] = "/.crosspoint/play_history.tmp";
constexpr size_t MOST_BYTES = 80 * 1024;

bool playing = false;
unsigned long startedMs = 0;
int64_t startedAt = 0;

bool read(const char* path, playstats::PlayStats& stats) {
  HalFile file;
  if (!Storage.exists(path) || !Storage.openFileForRead("PLAY", path, file)) return false;
  const size_t size = file.size();
  if (size == 0 || size > MOST_BYTES) return false;
  std::string data(size, '\0');
  const bool whole = file.read(&data[0], size) == static_cast<int>(size);
  file.close();
  return whole && stats.load(data);
}

void write(const playstats::PlayStats& stats) {
  const std::string data = stats.save();
  HalFile file;
  if (!Storage.openFileForWrite("PLAY", TEMP_PATH, file)) return;
  const bool written = file.write(data.data(), data.size()) == data.size();
  file.close();
  if (!written) {
    LOG_ERR("PLAY", "Could not save the play history");
    Storage.remove(TEMP_PATH);
    return;
  }
  // After a power cut between the two, load() finds the new one under its first name.
  if (Storage.exists(PATH)) Storage.remove(PATH);
  Storage.rename(TEMP_PATH, PATH);
}
}  // namespace

playstats::PlayStats playhistory::load() {
  playstats::PlayStats stats;
  if (!read(PATH, stats)) read(TEMP_PATH, stats);
  return stats;
}

int32_t playhistory::today() {
  const int64_t now = readingSessionLog::clockNow();
  return now > 0 ? readingstats::dayOf(now, readingSessionLog::zoneMinutes(now)) : playstats::NO_DAY;
}

void playhistory::begin(const playstats::Kind kind, const std::string& path, const std::string& title) {
  end();
  auto stats = load();
  stats.open(kind, path, title, today());
  write(stats);
  startedAt = readingSessionLog::clockNow();
  startedMs = millis();
  playing = true;
}

void playhistory::end() {
  if (!playing) return;
  playing = false;
  const uint32_t seconds = (millis() - startedMs) / 1000;
  if (seconds == 0) return;
  auto stats = load();
  stats.played(seconds, startedAt, startedAt > 0 ? readingSessionLog::zoneMinutes(startedAt) : 0);
  write(stats);
}
