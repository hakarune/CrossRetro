#pragma once

// War on the device. Tap to turn your card; everything else is KidsGame.

#include <memory>

#include "../KidsActivity.h"
#include "WarCore.h"

class WarActivity final : public kids::KidsGame<war::Game> {
 public:
  WarActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsGame<war::Game>("War", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override { war::deal(game, level, rng); }
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  bool autoStepDue() const override;
  void autoStep() override { war::flip(game); }
  uint32_t autoStepDelayMs() const override { return 500; }
  bool dealt() const override { return game.dealt != 0; }
  bool over() const override { return war::over(game); }
  int winner() const override { return war::winner(game); }
  int seatToAct() const override { return game.turn; }
  void resultLine(char* out, size_t size) const override;
  bool plausible(const war::Game& state) const override { return war::plausible(state); }

 private:
  void drawNumberCard(toybox::Screen& screen, const freeink::ui::Rect& rect, int value);
};
