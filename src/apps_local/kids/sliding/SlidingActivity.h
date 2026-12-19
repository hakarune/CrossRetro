#pragma once

// The sliding picture puzzle on the device. KidsSolo, no second player.

#include <memory>

#include "../KidsActivity.h"
#include "SlidingCore.h"

class SlidingActivity final : public kids::KidsSolo<sliding::Game> {
 public:
  SlidingActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsSolo<sliding::Game>("Sliding", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override;
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  bool over() const override { return sliding::solved(game); }
  int winner() const override { return 0; }
  void resultLine(char* out, size_t size) const override;
  void drawResult(toybox::Screen& screen, const freeink::ui::Rect& area) override;

 private:
  freeink::ui::Rect boardRect(const freeink::ui::Rect& area) const;
  void drawBoard(toybox::Screen& screen, const freeink::ui::Rect& area, bool whole);

  freeink::ui::Rect board{};
  int lastPicture = -1;
  uint8_t bits[kidsart::kBigBytes] = {};
  // One piece cut out of the picture, at most 200 / 3 = 67 pixels square.
  uint8_t piece[((kidsart::kBigSide / 3 + 8) / 8) * (kidsart::kBigSide / 3 + 1)] = {};
};
