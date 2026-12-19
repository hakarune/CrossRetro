#pragma once

// Go Fish on the device. The table and its taps; everything else is KidsGame.

#include <memory>

#include "../KidsActivity.h"
#include "GoFishCore.h"

class GoFishActivity final : public kids::KidsGame<gofish::Game> {
 public:
  GoFishActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsGame<gofish::Game>("GoFish", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override;
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  bool autoStepDue() const override;
  void autoStep() override;
  uint32_t autoStepDelayMs() const override { return 2200; }
  bool dealt() const override { return game.dealt != 0; }
  bool over() const override { return gofish::over(game); }
  int winner() const override { return gofish::winner(game); }
  int seatToAct() const override { return game.turn; }
  void resultLine(char* out, size_t size) const override;
  bool plausible(const gofish::Game& state) const override { return gofish::plausible(state); }

 private:
  // The ranks in `seat`'s hand, in rank order; returns how many.
  int hand(int seat, int* ranks) const;
  void message(char* out, size_t size) const;

  gofish::Brain brain;
  freeink::ui::Rect handArea{};
};
