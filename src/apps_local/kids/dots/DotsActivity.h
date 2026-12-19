#pragma once

// Dots & Boxes on the device. The grid and its taps; everything else is
// KidsGame.

#include <memory>

#include "../KidsActivity.h"
#include "DotsCore.h"

class DotsActivity final : public kids::KidsGame<dots::Game> {
 public:
  DotsActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsGame<dots::Game>("Dots", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override { dots::deal(game, level); }
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  bool autoStepDue() const override;
  void autoStep() override;
  uint32_t autoStepDelayMs() const override { return 1100; }
  bool dealt() const override { return game.dealt != 0; }
  bool over() const override { return dots::over(game); }
  int winner() const override { return dots::winner(game); }
  int seatToAct() const override { return game.turn; }
  void resultLine(char* out, size_t size) const override;
  void drawResult(toybox::Screen& screen, const freeink::ui::Rect& area) override { drawGrid(screen, area); }
  bool plausible(const dots::Game& state) const override { return dots::plausible(state); }

 private:
  void drawGrid(toybox::Screen& screen, const freeink::ui::Rect& area);
  // The grid's geometry inside an area: origin and spacing.
  void layout(const freeink::ui::Rect& area, int& left, int& top, int& step) const;

  freeink::ui::Rect gridArea{};
};
