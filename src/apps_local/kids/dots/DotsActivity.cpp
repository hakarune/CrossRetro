#include "DotsActivity.h"

#include <Memory.h>

#include <cstdio>
#include <cstdlib>

#include "../../ui/Toybox.h"
#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

const char* const kHowTo[] = {
    "TAP BETWEEN TWO DOTS THAT ARE NEXT TO EACH OTHER TO DRAW A LINE.",
    "DRAW THE FOURTH SIDE OF A BOX AND THE BOX IS YOURS. THEN YOU DRAW AGAIN!",
    "TRY NOT TO DRAW THE THIRD SIDE OF A BOX: THE OTHER PLAYER CAN FINISH IT.",
    "WHOEVER HAS THE MOST BOXES AT THE END WINS. THE LEVEL SETS THE SIZE, AND HOW CAREFUL THE DEVICE IS.",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "DOTS & BOXES";
  spec.howTo = kHowTo;
  spec.howToCount = 4;
  spec.vsDevice = true;
  spec.pass = true;
  spec.nearby = true;
  spec.linkId = linkplay::GameId::DotsBoxes;
  spec.levelSlot = 5;
  spec.picture = 27;  // the hedgehog
  return spec;
}();

}  // namespace

std::unique_ptr<Activity> DotsActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<DotsActivity>(renderer, mappedInput);
}

const kids::Spec& DotsActivity::spec() const { return kSpec; }

bool DotsActivity::autoStepDue() const {
  return mode == kids::Mode::Device && game.dealt != 0 && !dots::over(game) && game.turn == 1;
}

void DotsActivity::autoStep() { dots::play(game, dots::choose(game, level, rng)); }

void DotsActivity::layout(const fui::Rect& area, int& left, int& top, int& step) const {
  const int n = game.cols < 1 ? 3 : game.cols;
  const int span = (area.width < area.height ? area.width : area.height) - 40;
  step = span / n;
  left = area.x + (area.width - step * n) / 2;
  top = area.y + (area.height - step * n) / 2;
}

void DotsActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  (void)event;
  int left = 0;
  int top = 0;
  int step = 1;
  layout(gridArea, left, top, step);
  // The nearest line's midpoint, if it is close enough to mean that line.
  int best = -1;
  int bestKind = 0;
  int bestDistance = step * step / 4;
  for (int r = 0; r <= game.rows; ++r) {
    for (int c = 0; c < game.cols; ++c) {
      const int mx = left + c * step + step / 2;
      const int my = top + r * step;
      const int d = (x - mx) * (x - mx) + (y - my) * (y - my);
      if (d < bestDistance && game.h[r * game.cols + c] == 0) {
        bestDistance = d;
        best = r * game.cols + c;
        bestKind = 1;
      }
    }
  }
  for (int r = 0; r < game.rows; ++r) {
    for (int c = 0; c <= game.cols; ++c) {
      const int mx = left + c * step;
      const int my = top + r * step + step / 2;
      const int d = (x - mx) * (x - mx) + (y - my) * (y - my);
      if (d < bestDistance && game.v[r * (game.cols + 1) + c] == 0) {
        bestDistance = d;
        best = r * (game.cols + 1) + c;
        bestKind = 2;
      }
    }
  }
  if (best < 0) return;
  if (dots::play(game, dots::Line{static_cast<uint8_t>(bestKind), static_cast<uint8_t>(best)}) >= 0) changed();
}

void DotsActivity::drawGrid(toybox::Screen& screen, const fui::Rect& area) {
  int left = 0;
  int top = 0;
  int step = 1;
  layout(area, left, top, step);
  const fui::Paint ink = fui::Paint::solid(fui::Color::Black);
  // Boxes: seat 0's dark, seat 1's light, so the board says who is winning.
  for (int r = 0; r < game.rows; ++r) {
    for (int c = 0; c < game.cols; ++c) {
      const uint8_t owner = game.box[r * game.cols + c];
      if (owner == 0) continue;
      const fui::Rect cell =
          fui::makeRect(static_cast<int16_t>(left + c * step + 6), static_cast<int16_t>(top + r * step + 6),
                        static_cast<int16_t>(step - 12), static_cast<int16_t>(step - 12));
      screen.target().fill(cell, fui::Paint::dither(owner == 1 ? fui::Color::DarkGray : fui::Color::LightGray));
    }
  }
  for (int r = 0; r <= game.rows; ++r) {
    for (int c = 0; c < game.cols; ++c) {
      const int i = r * game.cols + c;
      if (game.h[i] == 0) continue;
      const bool last = game.lastKind == 1 && game.lastIndex == i;
      screen.target().fill(
          fui::makeRect(static_cast<int16_t>(left + c * step), static_cast<int16_t>(top + r * step - (last ? 4 : 2)),
                        static_cast<int16_t>(step), static_cast<int16_t>(last ? 8 : 5)),
          ink);
    }
  }
  for (int r = 0; r < game.rows; ++r) {
    for (int c = 0; c <= game.cols; ++c) {
      const int i = r * (game.cols + 1) + c;
      if (game.v[i] == 0) continue;
      const bool last = game.lastKind == 2 && game.lastIndex == i;
      screen.target().fill(
          fui::makeRect(static_cast<int16_t>(left + c * step - (last ? 4 : 2)), static_cast<int16_t>(top + r * step),
                        static_cast<int16_t>(last ? 8 : 5), static_cast<int16_t>(step)),
          ink);
    }
  }
  for (int r = 0; r <= game.rows; ++r) {
    for (int c = 0; c <= game.cols; ++c) {
      toybox::disc(screen, static_cast<int16_t>(left + c * step), static_cast<int16_t>(top + r * step), 8,
                   fui::Color::Black);
    }
  }
}

void DotsActivity::buildPlay(toybox::Screen& screen) {
  kidsui::playChrome(screen, "DOTS & BOXES");
  char status[40];
  if (mode == kids::Mode::Device && game.turn == 1) {
    std::snprintf(status, sizeof(status), "THE DEVICE IS DRAWING");
  } else if (mode == kids::Mode::Link) {
    std::snprintf(status, sizeof(status), "%s", game.turn == linkSeat() ? "YOUR TURN" : "THEIR TURN");
  } else if (mode == kids::Mode::Pass) {
    std::snprintf(status, sizeof(status), "PLAYER %d'S TURN", game.turn + 1);
  } else {
    std::snprintf(status, sizeof(status), "YOUR TURN");
  }
  bottomPill(screen, status);
  char score[64];
  std::snprintf(score, sizeof(score), "%s (DARK): %d    %s (LIGHT): %d", seatName(0), game.score[0], seatName(1),
                game.score[1]);
  kidsui::line(screen, screen.takeTop(30, toybox::kGutter), score, toybox::kTileFont);
  gridArea = screen.body();
  drawGrid(screen, gridArea);
}

void DotsActivity::resultLine(char* out, const size_t size) const {
  std::snprintf(out, size, "%d BOXES TO %d", game.score[0] > game.score[1] ? game.score[0] : game.score[1],
                game.score[0] > game.score[1] ? game.score[1] : game.score[0]);
}
