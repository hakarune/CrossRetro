#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "stats/ReadingStats.h"

// Which games were played, how long, and the medals for it. No card and no clock in here:
// PlayHistory keeps it on the card.
namespace playstats {

using readingstats::NO_DAY;

// Saved as numbers: add new ones at the end.
enum class Kind : uint8_t { GameBoy, Apple2, Story, App, Count };

struct Game {
  Kind kind = Kind::App;
  std::string path;   // the game's file, or the folder of an app
  std::string title;
  uint32_t seconds = 0;
  uint32_t plays = 0;
  int32_t lastDay = NO_DAY;  // NO_DAY while the clock was never set
};

enum class MedalKind : uint8_t {
  Games,        // different games played
  Hours,        // hours played in all
  Streak,       // days in a row
  Cartridge,    // a Game Boy game
  Disk,         // an Apple II disk
  Story,        // a text adventure
  AllMachines,  // all three
  LongPlay,     // an hour at once
  Devoted,      // hours in one game
  NightOwl,     // played between midnight and 4
};

struct Medal {
  MedalKind kind;
  uint16_t goal;
};

// Saved by position: add new medals at the end.
constexpr Medal MEDALS[] = {
    {MedalKind::Games, 1},       {MedalKind::Games, 5},    {MedalKind::Games, 10},   {MedalKind::Games, 25},
    {MedalKind::Hours, 1},       {MedalKind::Hours, 10},   {MedalKind::Hours, 50},   {MedalKind::Hours, 100},
    {MedalKind::Streak, 3},      {MedalKind::Streak, 7},   {MedalKind::Streak, 30},  {MedalKind::Cartridge, 1},
    {MedalKind::Disk, 1},        {MedalKind::Story, 1},    {MedalKind::AllMachines, 3}, {MedalKind::LongPlay, 1},
    {MedalKind::Devoted, 5},     {MedalKind::NightOwl, 1},
};
constexpr int MEDAL_COUNT = sizeof(MEDALS) / sizeof(MEDALS[0]);
constexpr int MOST_MEDALS = 32;  // room in the file
static_assert(MEDAL_COUNT <= MOST_MEDALS);

constexpr size_t MOST_GAMES = 60;            // the least played of the others makes room for a new one
constexpr uint32_t COUNTED_SECONDS = 60;     // a look at a game is not playing it
constexpr uint32_t NIGHT_SECONDS = 600;
constexpr uint32_t MOST_SECONDS = 86400;     // at once

// "Tetris (World) (Rev 1).gb" is "Tetris".
std::string titleFromFile(const std::string& path);

class PlayStats {
 public:
  // Puts the game first, as the one to go on with.
  void open(Kind kind, const std::string& path, const std::string& title, int32_t today);
  // Time in the game opened last. `start` is Unix time, 0 while the clock is not set.
  void played(uint32_t seconds, int64_t start, int32_t zoneMinutes);

  // The latest first.
  const std::vector<Game>& games() const { return list; }
  // Places in games(), the most played first; those with less than COUNTED_SECONDS are left out.
  std::vector<int> mostPlayed() const;

  uint32_t totalSeconds() const { return total; }
  uint32_t gamesPlayed() const { return played_; }
  int streak(int32_t today) const;
  int longestStreak() const { return bestRun; }

  bool earned(int medal) const { return earnedBits >> medal & 1; }
  int32_t earnedDay(int medal) const { return medalDay[medal]; }  // NO_DAY when the clock was not set
  int earnedCount() const;
  int newestMedal() const { return newest; }  // -1 for none
  uint32_t medalProgress(int medal, int32_t today) const;
  // The one closest to being earned, or -1. `machines`: this reader has the Game Boy and the Apple II.
  int nextMedal(int32_t today, bool machines) const;
  // Whether this reader can earn it.
  static bool possible(int medal, bool machines);

  std::string save() const;
  // False, and empty, when it is not such a file.
  bool load(const std::string& data);

  // Leaves the totals and medals, for a screen that has taken what it shows.
  void dropGames() { list.clear(); }

 private:
  void award(int32_t today);
  void give(MedalKind kind, uint32_t value, int32_t today);

  std::vector<Game> list;
  uint32_t total = 0;
  uint32_t played_ = 0;
  uint32_t machineBits = 0;  // the kinds played
  uint32_t mostInOne = 0;    // seconds
  int32_t run = 0;
  int32_t bestRun = 0;
  int32_t lastCountedDay = NO_DAY;
  int32_t today_ = NO_DAY;    // the day secondsToday belongs to
  uint32_t secondsToday = 0;
  uint32_t earnedBits = 0;
  int32_t newest = -1;
  int32_t medalDay[MOST_MEDALS];

 public:
  PlayStats() {
    for (int32_t& day : medalDay) day = NO_DAY;
  }
};

}  // namespace playstats
