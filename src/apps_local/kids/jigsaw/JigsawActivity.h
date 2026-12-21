#pragma once

// The jigsaw on the device. KidsSolo, no second player.
//
// Before each puzzle a picture is chosen: BMPs in /puzzles on the card, then
// the wallpapers in /sleep, then the kids games' own pictures, so there is
// always something to play. The picture is scaled to the board as it is read,
// one row at a time; only the board-sized black and white copy is kept.

#include <memory>

#include "../KidsActivity.h"
#include "JigsawCore.h"

class JigsawActivity final : public kids::KidsSolo<jigsaw::Game> {
 public:
  JigsawActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsSolo<jigsaw::Game>("Jigsaw", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override;
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  void onSideKey(bool forward) override;
  bool over() const override { return !choosing && jigsaw::solved(game); }
  int winner() const override { return 0; }
  void resultLine(char* out, size_t size) const override;
  void drawResult(toybox::Screen& screen, const freeink::ui::Rect& area) override;

 private:
  // Where the board and the tray go; the same sums buildPlay's layout makes.
  void layout(int16_t& boxW, int16_t& boxH) const;
  int pictureCount() const { return cardCount + kidsart::bigCount(); }
  void countCard();
  void choose(int index);
  bool loadCard(int index);
  bool loadBuiltIn(int index);
  void buildChooser(toybox::Screen& screen);
  void drawBoard(toybox::Screen& screen, int x, int y);
  // What the board shows depends on only these; a change means redrawing it.
  uint32_t boardKey() const;
  void renderBoard(uint8_t* out) const;
  void drawTray(toybox::Screen& screen, const freeink::ui::Rect& area);
  freeink::ui::Rect slotRect(const freeink::ui::Rect& area, int slot) const;
  int slots() const { return jigsaw::traySlots(level); }

  // Choosing a picture, before the pieces are cut.
  bool choosing = true;
  // Pictures on the card: /puzzles first, then /sleep.
  int puzzlesCount = 0;
  int cardCount = 0;
  bool counted = false;
  int current = 0;
  bool loaded = false;
  char name[40] = {};
  // The picture at board size, BW1, and its size.
  std::unique_ptr<uint8_t[]> bits;
  int bitsBytes = 0;
  int pictureW = 0;
  int pictureH = 0;
  // Bumped whenever `bits` gets a new picture, so the board cache knows.
  uint32_t pictureSerial = 0;
  // owner() and onCut() precomputed for the current puzzle (about 1 KB).
  jigsaw::Cuts cuts;
  // The board as last drawn, BW1, the same size as `bits` (at most 32 KB).
  // Kept because drawing it from the pieces is the slow part of a tap and
  // picking a piece up does not change it. Null if memory was short: then
  // the board is drawn from the pieces every time, as before.
  std::unique_ptr<uint8_t[]> boardBits;
  // drawTray's picture column for each drawn column of a piece (1 KB).
  int16_t trayColumn[jigsaw::kMaxWidth] = {};
  uint32_t boardBitsKey = 0;
  bool boardBitsValid = false;
  // A line for the status capsule after a tap ("NOT THERE").
  const char* note = nullptr;

  freeink::ui::Rect board{};
  freeink::ui::Rect tray{};
};
