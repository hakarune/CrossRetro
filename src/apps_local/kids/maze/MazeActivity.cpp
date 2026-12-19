#include "MazeActivity.h"

#include <Memory.h>

#include <cstdio>

#include "../../ui/Toybox.h"
#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

const char* const kHowTo[] = {
    "HELP YOUR FRIEND FIND THE WAY FROM THE TOP CORNER TO THE STAR AT THE BOTTOM.",
    "TAP A SQUARE IN A STRAIGHT LINE FROM YOUR FRIEND, WITH NO WALL IN THE WAY, AND THEY WALK THERE.",
    "THE DOTS SHOW WHERE YOU HAVE BEEN. EVERY MAZE IS NEW, AND THE LEVEL SETS HOW BIG IT IS.",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "MAZES";
  spec.levels[0] = "SMALL";
  spec.levels[1] = "MEDIUM";
  spec.levels[2] = "BIG";
  spec.howTo = kHowTo;
  spec.howToCount = 3;
  spec.levelSlot = 7;
  spec.picture = 26;  // the snail
  return spec;
}();

// Friends who walk the maze: animals with a clear shape at small sizes.
constexpr uint8_t kHeroes[] = {0, 1, 3, 7, 8, 11, 13, 14};
constexpr int kStar = 29;

}  // namespace

std::unique_ptr<Activity> MazeActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<MazeActivity>(renderer, mappedInput);
}

const kids::Spec& MazeActivity::spec() const { return kSpec; }

void MazeActivity::newGame() {
  maze::generate(game, level, rng, kHeroes[rng.below(static_cast<int>(sizeof(kHeroes)))]);
}

void MazeActivity::layout(const fui::Rect& area, int& left, int& top, int& cell) const {
  const int cols = game.cols < 1 ? 1 : game.cols;
  const int rows = game.rows < 1 ? 1 : game.rows;
  cell = area.width / cols;
  if (area.height / rows < cell) cell = area.height / rows;
  left = area.x + (area.width - cell * cols) / 2;
  top = area.y + (area.height - cell * rows) / 2;
}

void MazeActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  (void)event;
  int left = 0;
  int top = 0;
  int cell = 1;
  layout(mazeArea, left, top, cell);
  if (x < left || y < top) return;
  const int cx = (x - left) / cell;
  const int cy = (y - top) / cell;
  if (maze::walk(game, cx, cy)) changed();
}

void MazeActivity::drawMaze(toybox::Screen& screen, const fui::Rect& area) {
  int left = 0;
  int top = 0;
  int cell = 1;
  layout(area, left, top, cell);
  const fui::Paint ink = fui::Paint::solid(fui::Color::Black);
  const int weight = cell >= 50 ? 5 : 4;
  for (int y = 0; y < game.rows; ++y) {
    for (int x = 0; x < game.cols; ++x) {
      const uint8_t here = game.cell[y * game.cols + x];
      const int px = left + x * cell;
      const int py = top + y * cell;
      if (here & maze::kVisited) {
        toybox::disc(screen, static_cast<int16_t>(px + cell / 2), static_cast<int16_t>(py + cell / 2),
                     static_cast<int16_t>(cell / 9 < 3 ? 3 : cell / 9), fui::Color::Black);
      }
      if (here & maze::kRight) {
        screen.target().fill(
            fui::makeRect(static_cast<int16_t>(px + cell - weight / 2), static_cast<int16_t>(py - weight / 2),
                          static_cast<int16_t>(weight), static_cast<int16_t>(cell + weight)),
            ink);
      }
      if (here & maze::kBottom) {
        screen.target().fill(
            fui::makeRect(static_cast<int16_t>(px - weight / 2), static_cast<int16_t>(py + cell - weight / 2),
                          static_cast<int16_t>(cell + weight), static_cast<int16_t>(weight)),
            ink);
      }
    }
  }
  // The outer wall's top and left edges, which no square owns.
  screen.target().fill(fui::makeRect(static_cast<int16_t>(left - weight / 2), static_cast<int16_t>(top - weight / 2),
                                     static_cast<int16_t>(cell * game.cols + weight), static_cast<int16_t>(weight)),
                       ink);
  screen.target().fill(fui::makeRect(static_cast<int16_t>(left - weight / 2), static_cast<int16_t>(top - weight / 2),
                                     static_cast<int16_t>(weight), static_cast<int16_t>(cell * game.rows + weight)),
                       ink);

  const int pad = weight + 1;
  const int gx = left + (game.cols - 1) * cell;
  const int gy = top + (game.rows - 1) * cell;
  if (!maze::solved(game)) {
    kidsui::picture(screen,
                    fui::makeRect(static_cast<int16_t>(gx + pad), static_cast<int16_t>(gy + pad),
                                  static_cast<int16_t>(cell - pad * 2), static_cast<int16_t>(cell - pad * 2)),
                    kidsart::cardBits(kStar), kidsart::kCardSide, kidsart::kCardSide);
  }
  const int hx = left + game.x * cell;
  const int hy = top + game.y * cell;
  screen.target().fill(fui::makeRect(static_cast<int16_t>(hx + pad), static_cast<int16_t>(hy + pad),
                                     static_cast<int16_t>(cell - pad * 2), static_cast<int16_t>(cell - pad * 2)),
                       fui::Paint::solid(fui::Color::White));
  kidsui::picture(screen,
                  fui::makeRect(static_cast<int16_t>(hx + pad), static_cast<int16_t>(hy + pad),
                                static_cast<int16_t>(cell - pad * 2), static_cast<int16_t>(cell - pad * 2)),
                  kidsart::cardBits(game.hero), kidsart::kCardSide, kidsart::kCardSide);
}

void MazeActivity::buildPlay(toybox::Screen& screen) {
  char right[24];
  std::snprintf(right, sizeof(right), "%d STEPS", game.steps);
  kidsui::playChrome(screen, "MAZES", right);
  char help[64];
  std::snprintf(help, sizeof(help), "TAKE THE %s TO THE STAR", kidsart::cardLabel(game.hero));
  kidsui::statusPill(screen, help);
  mazeArea = screen.body();
  drawMaze(screen, mazeArea);
}

void MazeActivity::resultLine(char* out, const size_t size) const {
  std::snprintf(out, size, "THE %s FOUND THE STAR IN %d STEPS", kidsart::cardLabel(game.hero), game.steps);
}
