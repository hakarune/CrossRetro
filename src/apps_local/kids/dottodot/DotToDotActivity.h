#pragma once

// Dot to Dot on the device. A puzzle: KidsSolo, no second player.

#include <memory>

#include "../KidsActivity.h"
#include "DotToDotCore.h"

class DotToDotActivity final : public kids::KidsSolo<dottodot::Game> {
 public:
  DotToDotActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsSolo<dottodot::Game>("DotToDot", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override;
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  bool over() const override { return game.done != 0; }
  int winner() const override { return 0; }
  const char* soloHeadline() const override;
  void drawResult(toybox::Screen& screen, const freeink::ui::Rect& area) override { drawPage(screen, area); }

 private:
  void drawPage(toybox::Screen& screen, const freeink::ui::Rect& area);
  freeink::ui::Rect pageRect(const freeink::ui::Rect& area) const;

  freeink::ui::Rect page{};
  mutable char headline[32] = {};
  int lastPicture = -1;
  uint8_t bits[kidsart::kBigBytes] = {};
};
