#include "PlayStats.h"

#include <algorithm>
#include <cstring>

namespace playstats {
namespace {
constexpr char MAGIC[4] = {'C', 'R', 'P', 'H'};
constexpr uint8_t VERSION = 1;
constexpr size_t MOST_TEXT = 512;

uint32_t hash(const char* data, const size_t size) {
  uint32_t h = 2166136261u;
  for (size_t i = 0; i < size; ++i) h = (h ^ static_cast<uint8_t>(data[i])) * 16777619u;
  return h;
}

void put(std::string& out, const uint32_t value) {
  for (int i = 0; i < 4; ++i) out.push_back(static_cast<char>(value >> (8 * i)));
}

void putText(std::string& out, const std::string& text) {
  const size_t length = std::min(text.size(), MOST_TEXT);
  put(out, static_cast<uint32_t>(length));
  out.append(text, 0, length);
}

struct Reader {
  const std::string& data;
  size_t at;
  bool ok = true;

  uint32_t number() {
    if (!ok || data.size() - at < 4) {
      ok = false;
      return 0;
    }
    uint32_t value = 0;
    for (int i = 0; i < 4; ++i) value |= static_cast<uint32_t>(static_cast<uint8_t>(data[at++])) << (8 * i);
    return value;
  }
  std::string text() {
    const uint32_t length = number();
    if (!ok || length > MOST_TEXT || data.size() - at < length) {
      ok = false;
      return "";
    }
    at += length;
    return data.substr(at - length, length);
  }
};

uint32_t bit(const Kind kind) { return 1u << static_cast<int>(kind); }
}  // namespace

std::string titleFromFile(const std::string& path) {
  std::string name = path.substr(path.find_last_of('/') + 1);
  const size_t dot = name.find_last_of('.');
  if (dot != std::string::npos && dot > 0) name.resize(dot);
  std::replace(name.begin(), name.end(), '_', ' ');
  // What the collectors add: "(World)", "[!]".
  const size_t notes = std::min(name.find(" ("), name.find(" ["));
  if (notes != std::string::npos && notes > 0) name.resize(notes);
  while (!name.empty() && name.back() == ' ') name.pop_back();
  return name;
}

void PlayStats::open(const Kind kind, const std::string& path, const std::string& title, const int32_t today) {
  auto found = std::find_if(list.begin(), list.end(),
                            [&](const Game& game) { return game.kind == kind && game.path == path; });
  if (found == list.end()) {
    if (list.size() >= MOST_GAMES) {
      list.erase(std::min_element(list.begin() + 1, list.end(),
                                  [](const Game& a, const Game& b) { return a.seconds < b.seconds; }));
    }
    Game game;
    game.kind = kind;
    game.path = path;
    list.insert(list.begin(), std::move(game));
  } else {
    std::rotate(list.begin(), found, found + 1);
  }
  Game& game = list.front();
  game.title = title;
  ++game.plays;
  if (today != NO_DAY) game.lastDay = today;
}

void PlayStats::played(uint32_t seconds, const int64_t start, const int32_t zoneMinutes) {
  if (list.empty() || seconds == 0) return;
  seconds = std::min(seconds, MOST_SECONDS);
  Game& game = list.front();
  const bool counted = game.seconds >= COUNTED_SECONDS;
  game.seconds += seconds;
  total += seconds;
  if (game.seconds >= COUNTED_SECONDS) {
    if (!counted) ++played_;
    machineBits |= bit(game.kind);
  }
  mostInOne = std::max(mostInOne, game.seconds);

  const int32_t day = start > 0 ? readingstats::dayOf(start, zoneMinutes) : NO_DAY;
  if (day != NO_DAY) {
    game.lastDay = day;
    if (day != today_) {
      today_ = day;
      secondsToday = 0;
    }
    secondsToday += seconds;
    if (secondsToday >= COUNTED_SECONDS && day != lastCountedDay) {
      run = lastCountedDay != NO_DAY && day == lastCountedDay + 1 ? run + 1 : 1;
      bestRun = std::max(bestRun, run);
      lastCountedDay = day;
    }
    const int64_t local = start + static_cast<int64_t>(zoneMinutes) * 60;
    const int hour = static_cast<int>((local % 86400 + 86400) % 86400 / 3600);
    if (hour < 4 && seconds >= NIGHT_SECONDS) give(MedalKind::NightOwl, 1, day);
  }
  give(MedalKind::LongPlay, seconds / 3600, day);
  award(day);
}

void PlayStats::award(const int32_t today) {
  give(MedalKind::Games, played_, today);
  give(MedalKind::Hours, total / 3600, today);
  give(MedalKind::Streak, bestRun, today);
  give(MedalKind::Devoted, mostInOne / 3600, today);
  const bool cartridge = machineBits & bit(Kind::GameBoy);
  const bool disk = machineBits & bit(Kind::Apple2);
  const bool story = machineBits & bit(Kind::Story);
  give(MedalKind::Cartridge, cartridge, today);
  give(MedalKind::Disk, disk, today);
  give(MedalKind::Story, story, today);
  give(MedalKind::AllMachines, cartridge + disk + story, today);
}

void PlayStats::give(const MedalKind kind, const uint32_t value, const int32_t today) {
  for (int i = 0; i < MEDAL_COUNT; ++i) {
    if (MEDALS[i].kind != kind || value < MEDALS[i].goal || earned(i)) continue;
    earnedBits |= 1u << i;
    medalDay[i] = today;
    newest = i;
  }
}

std::vector<int> PlayStats::mostPlayed() const {
  std::vector<int> places;
  for (size_t i = 0; i < list.size(); ++i) {
    if (list[i].seconds >= COUNTED_SECONDS) places.push_back(static_cast<int>(i));
  }
  std::stable_sort(places.begin(), places.end(),
                   [this](const int a, const int b) { return list[a].seconds > list[b].seconds; });
  return places;
}

int PlayStats::streak(const int32_t today) const {
  if (today == NO_DAY || lastCountedDay == NO_DAY) return 0;
  return lastCountedDay == today || lastCountedDay == today - 1 ? run : 0;
}

int PlayStats::earnedCount() const {
  int count = 0;
  for (int i = 0; i < MEDAL_COUNT; ++i) count += earned(i);
  return count;
}

uint32_t PlayStats::medalProgress(const int medal, const int32_t today) const {
  switch (MEDALS[medal].kind) {
    case MedalKind::Games:
      return played_;
    case MedalKind::Hours:
      return total / 3600;
    case MedalKind::Streak:
      return static_cast<uint32_t>(streak(today));
    case MedalKind::Devoted:
      return mostInOne / 3600;
    case MedalKind::AllMachines:
      return ((machineBits & bit(Kind::GameBoy)) != 0) + ((machineBits & bit(Kind::Apple2)) != 0) +
             ((machineBits & bit(Kind::Story)) != 0);
    default:
      return earned(medal) ? 1 : 0;
  }
}

bool PlayStats::possible(const int medal, const bool machines) {
  const MedalKind kind = MEDALS[medal].kind;
  return machines ||
         (kind != MedalKind::Cartridge && kind != MedalKind::Disk && kind != MedalKind::AllMachines);
}

int PlayStats::nextMedal(const int32_t today, const bool machines) const {
  int best = -1;
  uint64_t bestShare = 0;
  for (int i = 0; i < MEDAL_COUNT; ++i) {
    if (earned(i) || !possible(i, machines)) continue;
    const uint64_t share = uint64_t{std::min<uint32_t>(medalProgress(i, today), MEDALS[i].goal)} * 1000 / MEDALS[i].goal;
    if (best >= 0 && share <= bestShare) continue;
    best = i;
    bestShare = share;
  }
  return best;
}

// "CRPH", the version, a hash of what follows, then numbers with their low byte first.
std::string PlayStats::save() const {
  std::string body;
  body.reserve(256 + list.size() * 80);
  for (const uint32_t value : {total, played_, machineBits, mostInOne, static_cast<uint32_t>(run),
                               static_cast<uint32_t>(bestRun), static_cast<uint32_t>(lastCountedDay),
                               static_cast<uint32_t>(today_), secondsToday, earnedBits, static_cast<uint32_t>(newest)}) {
    put(body, value);
  }
  for (const int32_t day : medalDay) put(body, static_cast<uint32_t>(day));
  put(body, static_cast<uint32_t>(list.size()));
  for (const Game& game : list) {
    put(body, static_cast<uint32_t>(game.kind));
    put(body, game.seconds);
    put(body, game.plays);
    put(body, static_cast<uint32_t>(game.lastDay));
    putText(body, game.path);
    putText(body, game.title);
  }
  std::string out(MAGIC, sizeof(MAGIC));
  out.push_back(static_cast<char>(VERSION));
  put(out, hash(body.data(), body.size()));
  return out + body;
}

bool PlayStats::load(const std::string& data) {
  *this = PlayStats();
  constexpr size_t HEAD = sizeof(MAGIC) + 1;
  if (data.size() < HEAD + 4 || memcmp(data.data(), MAGIC, sizeof(MAGIC)) != 0 || data[4] != VERSION) return false;
  Reader in{data, HEAD};
  if (in.number() != hash(data.data() + in.at, data.size() - in.at)) return false;
  total = in.number();
  played_ = in.number();
  machineBits = in.number();
  mostInOne = in.number();
  run = static_cast<int32_t>(in.number());
  bestRun = static_cast<int32_t>(in.number());
  lastCountedDay = static_cast<int32_t>(in.number());
  today_ = static_cast<int32_t>(in.number());
  secondsToday = in.number();
  earnedBits = in.number();
  newest = static_cast<int32_t>(in.number());
  for (int32_t& day : medalDay) day = static_cast<int32_t>(in.number());
  const uint32_t count = in.number();
  if (newest < -1 || newest >= MEDAL_COUNT || count > MOST_GAMES) in.ok = false;
  for (uint32_t i = 0; in.ok && i < count; ++i) {
    Game game;
    const uint32_t kind = in.number();
    if (kind >= static_cast<uint32_t>(Kind::Count)) in.ok = false;
    game.kind = static_cast<Kind>(kind);
    game.seconds = in.number();
    game.plays = in.number();
    game.lastDay = static_cast<int32_t>(in.number());
    game.path = in.text();
    game.title = in.text();
    if (in.ok) list.push_back(std::move(game));
  }
  if (!in.ok) *this = PlayStats();
  return in.ok;
}

}  // namespace playstats
