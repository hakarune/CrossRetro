#pragma once

// Night Lights on the device. KidsSolo, no second player.

#include <memory>

#include "../KidsActivity.h"
#include "LightsCore.h"

class LightsActivity final : public kids::KidsSolo<lights::Game> {
 public:
  LightsActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsSolo<lights::Game>("Lights", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override { lights::start(game, level, rng); }
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  bool over() const override { return lights::solved(game); }
  int winner() const override { return 0; }
  const char* soloHeadline() const override { return "GOODNIGHT, TOWN!"; }
  void resultLine(char* out, size_t size) const override;
  void drawResult(toybox::Screen& screen, const freeink::ui::Rect& area) override { drawGrid(screen, area); }

 private:
  freeink::ui::Rect gridRect(const freeink::ui::Rect& area) const;
  void drawGrid(toybox::Screen& screen, const freeink::ui::Rect& area);

  freeink::ui::Rect grid{};
};
