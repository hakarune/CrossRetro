#include "LightsActivity.h"

#include <Memory.h>

#include <cstdio>

#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

const char* const kHowTo[] = {
    "IT IS BEDTIME IN TOWN, BUT SOME WINDOWS STILL HAVE THEIR LIGHTS ON. A SUN MEANS ON, A MOON MEANS OFF.",
    "TAP A WINDOW TO SWITCH IT, AND THE WINDOWS ABOVE, BELOW AND BESIDE IT SWITCH TOO.",
    "TURN EVERY LIGHT OFF SO THE TOWN CAN SLEEP. THE LEVEL SETS HOW MANY WINDOWS THERE ARE.",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "NIGHT LIGHTS";
  spec.levels[0] = "3 BY 3";
  spec.levels[1] = "4 BY 4";
  spec.levels[2] = "5 BY 5";
  spec.howTo = kHowTo;
  spec.howToCount = 3;
  spec.levelSlot = 11;
  spec.picture = 31;  // the moon
  return spec;
}();

constexpr int kSun = 30;
constexpr int kMoon = 31;

}  // namespace

std::unique_ptr<Activity> LightsActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<LightsActivity>(renderer, mappedInput);
}

const kids::Spec& LightsActivity::spec() const { return kSpec; }

fui::Rect LightsActivity::gridRect(const fui::Rect& area) const {
  const int side = game.side < 1 ? 1 : game.side;
  int span = area.width < area.height ? area.width : area.height;
  span -= span % side;
  return fui::makeRect(static_cast<int16_t>(area.x + (area.width - span) / 2),
                       static_cast<int16_t>(area.y + (area.height - span) / 2), static_cast<int16_t>(span),
                       static_cast<int16_t>(span));
}

void LightsActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  (void)event;
  if (x < grid.x || y < grid.y || x >= grid.x + grid.width || y >= grid.y + grid.height) return;
  const int cell = grid.width / game.side;
  if (lights::tap(game, (x - grid.x) / cell, (y - grid.y) / cell)) changed();
}

void LightsActivity::drawGrid(toybox::Screen& screen, const fui::Rect& area) {
  const fui::Rect square = gridRect(area);
  const int side = game.side < 1 ? 1 : game.side;
  const int cell = square.width / side;
  const fui::Paint ink = fui::Paint::solid(fui::Color::Black);
  for (int i = 0; i < side * side; ++i) {
    const fui::Rect window = fui::makeRect(static_cast<int16_t>(square.x + i % side * cell + 5),
                                           static_cast<int16_t>(square.y + i / side * cell + 5),
                                           static_cast<int16_t>(cell - 10), static_cast<int16_t>(cell - 10));
    // A lit window is white with a sun; a dark one is grey with a moon on a
    // white disc, so the two differ in tone as well as in picture.
    if (game.on[i]) {
      screen.target().fill(window, fui::Paint::solid(fui::Color::White));
      screen.target().stroke(window, ink, 4);
      kidsui::picture(screen,
                      fui::makeRect(static_cast<int16_t>(window.x + 8), static_cast<int16_t>(window.y + 8),
                                    static_cast<int16_t>(window.width - 16), static_cast<int16_t>(window.height - 16)),
                      kidsart::cardBits(kSun), kidsart::kCardSide, kidsart::kCardSide);
    } else {
      screen.target().fill(window, fui::Paint::dither(fui::Color::DarkGray));
      const int r = window.width / 3;
      toybox::disc(screen, static_cast<int16_t>(window.x + window.width / 2),
                   static_cast<int16_t>(window.y + window.height / 2), static_cast<int16_t>(r), fui::Color::White);
      kidsui::picture(screen,
                      fui::makeRect(static_cast<int16_t>(window.x + window.width / 2 - r * 3 / 4),
                                    static_cast<int16_t>(window.y + window.height / 2 - r * 3 / 4),
                                    static_cast<int16_t>(r * 3 / 2), static_cast<int16_t>(r * 3 / 2)),
                      kidsart::cardBits(kMoon), kidsart::kCardSide, kidsart::kCardSide);
    }
  }
}

void LightsActivity::buildPlay(toybox::Screen& screen) {
  char right[24];
  std::snprintf(right, sizeof(right), "%d MOVES", game.moves);
  kidsui::playChrome(screen, "NIGHT LIGHTS", right);
  char status[40];
  std::snprintf(status, sizeof(status), "%d LIGHTS STILL ON", lights::lit(game));
  kidsui::statusPill(screen, lights::lit(game) == 1 ? "1 LIGHT STILL ON" : status);
  grid = gridRect(screen.body());
  drawGrid(screen, screen.body());
}

void LightsActivity::resultLine(char* out, const size_t size) const {
  std::snprintf(out, size, "ALL LIGHTS OFF IN %d MOVES", game.moves);
}
