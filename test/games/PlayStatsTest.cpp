#include <Arduino.h>
#include <HalStorage.h>
#include <gtest/gtest.h>

#include <string>

#include "src/games/PlayHistory.h"
#include "src/sync/ReadingSessionLog.h"

using namespace playstats;

namespace {
constexpr int64_t START = 1790812800;  // 2026-10-01 00:00 UTC
constexpr int64_t EVENING = START + 72000;
unsigned long nowMs = 0;
int64_t clockTime = 0;

int32_t day(const int64_t at) { return readingstats::dayOf(at, 0); }

int medal(const MedalKind kind, const int goal) {
  for (int i = 0; i < MEDAL_COUNT; ++i) {
    if (MEDALS[i].kind == kind && MEDALS[i].goal == goal) return i;
  }
  return -1;
}

void play(PlayStats& stats, const Kind kind, const std::string& path, const uint32_t seconds, const int64_t at) {
  stats.open(kind, path, titleFromFile(path), at > 0 ? day(at) : NO_DAY);
  stats.played(seconds, at, 0);
}
}  // namespace

unsigned long millis() { return nowMs; }
int64_t readingSessionLog::clockNow(bool*) { return clockTime; }
int readingSessionLog::zoneMinutes(int64_t) { return 0; }

TEST(PlayStats, TitlesComeFromFileNames) {
  EXPECT_EQ(titleFromFile("/Games/GB/Tobu Tobu Girl (World) (Rev 1).gb"), "Tobu Tobu Girl");
  EXPECT_EQ(titleFromFile("/Games/Apple2/My_Disk [a1].dsk"), "My Disk");
  EXPECT_EQ(titleFromFile("curses.z5"), "curses");
  EXPECT_EQ(titleFromFile("/x/(Untitled).gb"), "(Untitled)");
}

TEST(PlayStats, TheLastGameIsFirstAndTheMostPlayedAreRanked) {
  PlayStats stats;
  play(stats, Kind::GameBoy, "/a.gb", 600, EVENING);
  play(stats, Kind::App, "/plugins/b", 1200, EVENING);
  play(stats, Kind::Story, "/c.z5", 10, EVENING);
  ASSERT_EQ(stats.games().size(), 3u);
  EXPECT_EQ(stats.games()[0].path, "/c.z5");
  const auto top = stats.mostPlayed();
  ASSERT_EQ(top.size(), 2u);  // ten seconds are a look
  EXPECT_EQ(stats.games()[top[0]].path, "/plugins/b");
  EXPECT_EQ(stats.gamesPlayed(), 2u);
  play(stats, Kind::GameBoy, "/a.gb", 1200, EVENING);
  EXPECT_EQ(stats.games()[0].path, "/a.gb");
  EXPECT_EQ(stats.games()[0].plays, 2u);
  EXPECT_EQ(stats.games()[stats.mostPlayed()[0]].path, "/a.gb");
  EXPECT_EQ(stats.totalSeconds(), 3010u);
}

TEST(PlayStats, AFullListDropsTheLeastPlayedButKeepsTheTotals) {
  PlayStats stats;
  for (int i = 0; i < static_cast<int>(MOST_GAMES) + 5; ++i) {
    play(stats, Kind::GameBoy, "/" + std::to_string(i), i == 0 ? 5000 : 100 + i, EVENING);
  }
  EXPECT_EQ(stats.games().size(), MOST_GAMES);
  EXPECT_EQ(stats.gamesPlayed(), MOST_GAMES + 5);
  EXPECT_EQ(stats.games()[stats.mostPlayed()[0]].path, "/0");
  EXPECT_EQ(stats.games().front().path, "/" + std::to_string(MOST_GAMES + 4));
}

TEST(PlayStats, DaysInARow) {
  PlayStats stats;
  for (int i = 0; i < 3; ++i) play(stats, Kind::App, "/a", 300, EVENING + i * 86400);
  const int32_t last = day(EVENING) + 2;
  EXPECT_EQ(stats.streak(last), 3);
  EXPECT_EQ(stats.streak(last + 1), 3);  // today can still be played
  EXPECT_EQ(stats.streak(last + 2), 0);
  EXPECT_EQ(stats.streak(NO_DAY), 0);
  const int three = medal(MedalKind::Streak, 3);
  EXPECT_TRUE(stats.earned(three));
  EXPECT_EQ(stats.earnedDay(three), last);
  play(stats, Kind::App, "/a", 300, EVENING + 5 * 86400);
  EXPECT_EQ(stats.streak(last + 3), 1);
  EXPECT_EQ(stats.longestStreak(), 3);
}

TEST(PlayStats, MedalsForWhatWasPlayed) {
  PlayStats stats;
  EXPECT_EQ(stats.newestMedal(), -1);
  play(stats, Kind::GameBoy, "/a.gb", 3599, EVENING);
  EXPECT_TRUE(stats.earned(medal(MedalKind::Games, 1)));
  EXPECT_TRUE(stats.earned(medal(MedalKind::Cartridge, 1)));
  EXPECT_FALSE(stats.earned(medal(MedalKind::LongPlay, 1)));
  EXPECT_FALSE(stats.earned(medal(MedalKind::Hours, 1)));
  play(stats, Kind::Apple2, "/b.dsk", 3600, EVENING);
  EXPECT_TRUE(stats.earned(medal(MedalKind::LongPlay, 1)));
  EXPECT_TRUE(stats.earned(medal(MedalKind::Hours, 1)));
  const int all = medal(MedalKind::AllMachines, 3);
  EXPECT_FALSE(stats.earned(all));
  EXPECT_EQ(stats.medalProgress(all, day(EVENING)), 2u);
  EXPECT_EQ(stats.nextMedal(day(EVENING), true), all);
  EXPECT_FALSE(PlayStats::possible(stats.nextMedal(day(EVENING), false), true) &&
               stats.nextMedal(day(EVENING), false) == all);
  play(stats, Kind::Story, "/c.z5", 700, EVENING);
  EXPECT_TRUE(stats.earned(all));
  EXPECT_EQ(stats.newestMedal(), all);
  EXPECT_FALSE(stats.earned(medal(MedalKind::NightOwl, 1)));
  play(stats, Kind::Story, "/c.z5", 700, START + 86400 + 3600);
  EXPECT_TRUE(stats.earned(medal(MedalKind::NightOwl, 1)));
}

TEST(PlayStats, WorksWithoutAClock) {
  PlayStats stats;
  play(stats, Kind::App, "/a", 3700, 0);
  EXPECT_TRUE(stats.earned(medal(MedalKind::Hours, 1)));
  EXPECT_EQ(stats.earnedDay(medal(MedalKind::Hours, 1)), NO_DAY);
  EXPECT_FALSE(stats.earned(medal(MedalKind::NightOwl, 1)));
  EXPECT_EQ(stats.games()[0].lastDay, NO_DAY);
}

TEST(PlayStats, SavedAndRead) {
  PlayStats stats;
  play(stats, Kind::GameBoy, "/a.gb", 4000, EVENING);
  play(stats, Kind::App, "/plugins/b", 90, EVENING + 86400);
  const std::string data = stats.save();
  PlayStats again;
  ASSERT_TRUE(again.load(data));
  EXPECT_EQ(again.save(), data);
  EXPECT_EQ(again.games()[1].title, "a");
  EXPECT_EQ(again.streak(day(EVENING) + 1), 2);
  for (size_t size = 0; size < data.size(); ++size) EXPECT_FALSE(again.load(data.substr(0, size)));
  for (size_t i = 0; i < data.size(); ++i) {
    std::string broken = data;
    broken[i] ^= 4;
    EXPECT_FALSE(again.load(broken)) << i;
    EXPECT_TRUE(again.games().empty());
  }
}

TEST(PlayHistory, KeepsTheGameFromItsStart) {
  Storage.files.clear();
  clockTime = EVENING;
  nowMs = 1000;
  playhistory::end();  // nothing began
  EXPECT_TRUE(Storage.files.empty());
  playhistory::begin(Kind::GameBoy, "/a.gb", "A");
  EXPECT_EQ(playhistory::load().games().at(0).title, "A");  // a crash now loses only the time
  nowMs += 90000;
  playhistory::begin(Kind::App, "/plugins/b", "B");  // the first was never ended
  nowMs += 65000;
  playhistory::end();
  nowMs += 500000;
  playhistory::end();
  const auto stats = playhistory::load();
  ASSERT_EQ(stats.games().size(), 2u);
  EXPECT_EQ(stats.games()[0].seconds, 65u);
  EXPECT_EQ(stats.games()[1].seconds, 90u);
  EXPECT_EQ(playhistory::today(), day(EVENING));
}

TEST(PlayHistory, APowerCutWhileSaving) {
  Storage.files.clear();
  playhistory::begin(Kind::GameBoy, "/a.gb", "A");
  Storage.rename("/.crosspoint/play_history.bin", "/.crosspoint/play_history.tmp");
  EXPECT_EQ(playhistory::load().games().size(), 1u);
  Storage.files["/.crosspoint/play_history.bin"] = "junk";
  EXPECT_EQ(playhistory::load().games().size(), 1u);
}
