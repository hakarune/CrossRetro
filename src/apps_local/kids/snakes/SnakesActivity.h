#pragma once

// Snakes & Ladders on the device. The board and the die; everything else is
// KidsGame.

#include <memory>

#include "../KidsActivity.h"
#include "SnakesCore.h"

class SnakesActivity final : public kids::KidsGame<snakes::Game> {
 public:
  SnakesActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsGame<snakes::Game>("Snakes", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override { snakes::deal(game, level, rng); }
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  bool autoStepDue() const override;
  void autoStep() override { snakes::roll(game); }
  uint32_t autoStepDelayMs() const override { return 1800; }
  bool dealt() const override { return game.dealt != 0; }
  bool over() const override { return snakes::over(game); }
  int winner() const override { return snakes::winner(game); }
  int seatToAct() const override { return game.turn; }
  void drawResult(toybox::Screen& screen, const freeink::ui::Rect& area) override { drawBoard(screen, area); }
  bool plausible(const snakes::Game& state) const override { return snakes::plausible(state); }

 private:
  void drawBoard(toybox::Screen& screen, const freeink::ui::Rect& area);
};
