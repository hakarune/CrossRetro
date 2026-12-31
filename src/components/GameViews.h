#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "ReadingViews.h"
#include "games/PlayStats.h"

class GfxRenderer;

// The gaming home, the pages of game stats and the game widgets: layout and drawing only, from plain
// values, so host tests can draw them too.
namespace gameviews {

using readingviews::Box;

constexpr int MOST_TOP = 5;

struct Tile {
  playstats::Game game;
  std::string machine;                // "" for an app
  const uint8_t* builtin = nullptr;   // a picture in the store's icon format, in the firmware
  std::vector<uint8_t> own;           // or the app's
  const uint8_t* picture() const { return builtin ? builtin : own.empty() ? nullptr : own.data(); }
};

struct Model {
  std::vector<Tile> last;  // the game to go on with, or none
  std::vector<Tile> top;   // the most played first
  uint32_t totalSeconds = 0;
  uint32_t gamesPlayed = 0;
  bool clockKnown = false;
  int streak = 0;
  int medals = 0;
  int medalsToEarn = playstats::MEDAL_COUNT;  // on this reader
  int newestMedal = -1;
  int nextMedal = -1;
  uint32_t nextProgress = 0;
};

// 1-bit, 96 x 96, 1 is ink, drawn `size` pixels large.
void drawPicture(const GfxRenderer& renderer, const uint8_t* bits, int x, int y, int size);
void drawMedal(const GfxRenderer& renderer, int medal, bool earned, int x, int y, int size);
std::string medalTitle(int medal);

// The widgets' insides. `button`: it can be pressed, so it says so.
void drawResume(const GfxRenderer& renderer, Box box, const Model& model, bool button);
// Returns where the games stand, in the order of model.top.
std::vector<Box> drawTop(const GfxRenderer& renderer, Box box, const Model& model);
void drawMedals(const GfxRenderer& renderer, Box box, const Model& model);

// The gaming home. What can be chosen, in button order; the games of the shelf come after TOP.
enum class Spot : uint8_t { Resume, Top, Medals = Top + MOST_TOP, AllGames, Menu, Count };
struct HomeLayout {
  Box resume, totals, top, medals, allGames, menu;
};
HomeLayout layoutHome(const GfxRenderer& renderer, Box area);
// Returns the places of the shelf's games.
std::vector<Box> drawHome(const GfxRenderer& renderer, const HomeLayout& layout, const Model& model, Spot selected);

// Stats first, then the medals.
constexpr int PAGE_COUNT = 2;
void drawPage(const GfxRenderer& renderer, Box area, const playstats::PlayStats& stats, int32_t today, bool machines,
              int page);

}  // namespace gameviews
