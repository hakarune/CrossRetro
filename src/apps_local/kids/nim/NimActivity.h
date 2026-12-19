#pragma once

// Nim on the device, as rows of apples. Everything else is KidsGame.

#include <memory>

#include "../KidsActivity.h"
#include "NimCore.h"

class NimActivity final : public kids::KidsGame<nim::Game> {
 public:
  NimActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsGame<nim::Game>("Nim", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override;
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  bool autoStepDue() const override;
  void autoStep() override;
  uint32_t autoStepDelayMs() const override { return 1500; }
  bool dealt() const override { return game.dealt != 0; }
  bool over() const override { return nim::over(game); }
  int winner() const override { return nim::winner(game); }
  int seatToAct() const override { return game.turn; }
  void resultLine(char* out, size_t size) const override;
  bool plausible(const nim::Game& state) const override { return nim::plausible(state); }

 private:
  freeink::ui::Rect appleRect(const freeink::ui::Rect& area, int row, int i) const;

  freeink::ui::Rect rowsArea{};
};
