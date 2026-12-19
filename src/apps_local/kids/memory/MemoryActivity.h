#pragma once

// Memory on the device. The board and its taps; everything else is KidsGame.

#include <memory>

#include "../KidsActivity.h"
#include "MemoryCore.h"

class MemoryActivity final : public kids::KidsGame<memory::Game> {
 public:
  MemoryActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsGame<memory::Game>("Memory", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override;
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  bool autoStepDue() const override;
  void autoStep() override;
  uint32_t autoStepDelayMs() const override;
  bool dealt() const override { return game.dealt != 0; }
  bool over() const override { return memory::over(game); }
  int winner() const override { return memory::winner(game); }
  int seatToAct() const override { return game.turn; }
  void resultLine(char* out, size_t size) const override;
  void drawResult(toybox::Screen& screen, const freeink::ui::Rect& area) override;
  bool plausible(const memory::Game& state) const override { return memory::plausible(state); }

 private:
  void turnOver(int at);
  freeink::ui::Rect cardRect(const freeink::ui::Rect& area, int at) const;
  void drawTable(toybox::Screen& screen, const freeink::ui::Rect& area, bool reveal);

  memory::Brain brain;
  // Where the table was drawn, for turning a tap into a card.
  freeink::ui::Rect table{};
};
