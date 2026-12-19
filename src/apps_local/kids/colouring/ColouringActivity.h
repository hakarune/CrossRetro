#pragma once

// Colouring on the device. KidsSolo, no second player.

#include <memory>

#include "../KidsActivity.h"
#include "ColouringCore.h"

class ColouringActivity final : public kids::KidsSolo<colouring::Game> {
 public:
  ColouringActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsSolo<colouring::Game>("Colouring", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override;
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  void onSideKey(bool forward) override;
  bool over() const override { return game.done != 0; }
  int winner() const override { return 0; }
  const char* soloHeadline() const override;
  void drawResult(toybox::Screen& screen, const freeink::ui::Rect& area) override { drawPage(screen, area); }

 private:
  void drawPage(toybox::Screen& screen, const freeink::ui::Rect& area);
  freeink::ui::Rect pageRect(const freeink::ui::Rect& area) const;

  freeink::ui::Rect page{};
  mutable char headline[40] = {};
  int pages = 0;
  uint8_t bits[kidsart::kBigBytes] = {};
  uint8_t mask[kidsart::kBigBytes] = {};
};
