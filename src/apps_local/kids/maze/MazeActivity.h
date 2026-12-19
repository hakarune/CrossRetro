#pragma once

// Mazes on the device. A puzzle: KidsSolo, no second player.

#include <memory>

#include "../KidsActivity.h"
#include "MazeCore.h"

class MazeActivity final : public kids::KidsSolo<maze::Game> {
 public:
  MazeActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : kids::KidsSolo<maze::Game>("Maze", renderer, mappedInput) {}

  static std::unique_ptr<Activity> create(GfxRenderer& renderer, MappedInputManager& mappedInput);

 protected:
  const kids::Spec& spec() const override;
  void newGame() override;
  void buildPlay(toybox::Screen& screen) override;
  void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) override;
  bool over() const override { return maze::solved(game); }
  int winner() const override { return 0; }
  void resultLine(char* out, size_t size) const override;
  void drawResult(toybox::Screen& screen, const freeink::ui::Rect& area) override { drawMaze(screen, area); }

 private:
  void drawMaze(toybox::Screen& screen, const freeink::ui::Rect& area);
  void layout(const freeink::ui::Rect& area, int& left, int& top, int& cell) const;

  freeink::ui::Rect mazeArea{};
};
