#pragma once

// Old Maid on the device. The table and its taps; everything else is KidsGame.

#include <memory>

#include "../KidsActivity.h"
#include "OldMaidCore.h"

class OldMaidActivity final : public kids::KidsGame<oldmaid::Game> {
 public:
  OldMaidActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsGame<oldmaid::Game>("OldMaid", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override { oldmaid::deal(game, level, rng); }
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  bool autoStepDue() const override;
  void autoStep() override;
  uint32_t autoStepDelayMs() const override { return 2000; }
  bool dealt() const override { return game.dealt != 0; }
  bool over() const override { return oldmaid::over(game); }
  int winner() const override { return oldmaid::winner(game); }
  int seatToAct() const override { return game.turn; }
  void resultLine(char* out, size_t size) const override;
  void drawResult(toybox::Screen& screen, const freeink::ui::Rect& area) override;
  bool plausible(const oldmaid::Game& state) const override { return oldmaid::plausible(state); }

 private:
  int faceOf(uint8_t card) const;

  freeink::ui::Rect theirArea{};
};
