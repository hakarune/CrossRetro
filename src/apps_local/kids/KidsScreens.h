#pragma once

// The kids games' shared screens. Freestanding builders over plain models, the
// same contract as every other game's *Screens.h: no renderer, no storage, so
// host-tests/ui can build each one.
//
// One menu, one how-to, one pass-the-device screen and one result screen for
// all twelve games, plus the card and picture drawing they share. A game's own
// screen is only its board.

#include "../ui/ToyboxScreen.h"
#include "KidsArt.h"

namespace kidsui {

namespace fui = freeink::ui;

enum : fui::ActionId {
  ActionMenuRow = 1,
  ActionHowToNext = 2,
  ActionAgain = 3,
  ActionDone = 4,
  ActionReady = 5,
  // A game's own actions start here, so a game can never collide with the kit.
  ActionGame = 20,
};

enum class MenuRow : int16_t { Play = 0, Level, Pass, Nearby, HowTo, Count };

struct MenuModel {
  const char* title = "";
  // Under PLAY: "AGAINST THE DEVICE", or nothing for a puzzle.
  const char* playSubtitle = nullptr;
  const char* levelLabel = "NORMAL";
  bool pass = false;
  bool nearby = false;
  // One line over the rule, the session's record; empty draws nothing.
  const char* record = "";
  int selected = -1;
  // The picture the front door shows, a card index; -1 for none.
  int picture = -1;
};

struct HowToModel {
  const char* const* pages = nullptr;
  int count = 0;
  int page = 0;
};

struct ResultModel {
  const char* headline = "";
  const char* line = "";
};

struct PassModel {
  const char* title = "";
  // "PLAYER 2"
  const char* who = "";
};

// Which menu rows a game shows, in order. Fills `rows` and returns how many.
int menuRows(const MenuModel& model, MenuRow* rows);

void buildMenu(toybox::Screen& screen, const MenuModel& model);
void buildHowTo(toybox::Screen& screen, const char* title, const HowToModel& model);
// Returns the rect between the headline and the buttons, for the game to draw
// its finished board in.
fui::Rect buildResult(toybox::Screen& screen, const ResultModel& model);
void buildPass(toybox::Screen& screen, const PassModel& model);

// A play screen's header band; the body is what is left.
void playChrome(toybox::Screen& screen, const char* title, const char* rightLabel = nullptr);
// A capsule pinned to the bottom that says whose turn it is. Not a button.
void statusPill(toybox::Screen& screen, const char* label);
// A real button pinned to the bottom.
void actionPill(toybox::Screen& screen, const char* label, fui::ActionId action, int16_t value = 0);

// A centred line of text.
void line(toybox::Screen& screen, const fui::Rect& rect, const char* text, fui::FontId font,
          fui::TextAlign align = fui::TextAlign::Center, uint8_t maxLines = 1);

// Cards. A face is white with a frame, the picture contained in it and its
// name under it when the card is tall enough to carry one. `card` is a
// kidsart card index, or kOldMaidCard.
constexpr int kOldMaidCard = 255;
void cardFace(toybox::Screen& screen, const fui::Rect& rect, int card, bool label = true);
void cardBack(toybox::Screen& screen, const fui::Rect& rect, kidsart::Back back);
// A heavy ring round a card, for "this one".
void cardMark(toybox::Screen& screen, const fui::Rect& rect);
// An empty place where a card was.
void cardGap(toybox::Screen& screen, const fui::Rect& rect);

// Card `index` of `count`, laid out in rows in `area` as large as they fit
// (cards three wide to four tall), at most `maxColumns` across, centred.
fui::Rect cardGrid(const fui::Rect& area, int index, int count, int maxColumns);
// Which card of such a grid a tap landed on, with a little slack round each;
// -1 for none.
int cardGridAt(const fui::Rect& area, int count, int maxColumns, int x, int y);
// "A" or "AN" for a word, for sentences like "ASKED FOR AN OWL".
const char* article(const char* word);

// A BW1 bitmap contained in a rect.
void picture(toybox::Screen& screen, const fui::Rect& rect, const uint8_t* bits, int width, int height);

// A line as a square brush stepped along its run, so a diagonal is as heavy as
// a straight line. (Tic Tac Toe's strokeLine, which says why.)
void stroke(toybox::Screen& screen, int x0, int y0, int x1, int y1, int weight);

}  // namespace kidsui
