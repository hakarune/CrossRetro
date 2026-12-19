#include "ColouringActivity.h"

#include <Memory.h>

#include <cstdio>

#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

const char* const kHowTo[] = {
    "TAP A COLOUR AT THE BOTTOM, THEN TAP A SPACE IN THE PICTURE TO FILL IT.",
    "WHITE RUBS A SPACE OUT AGAIN. THE SIDE BUTTONS CHANGE THE COLOUR TOO.",
    "TAP DONE WHEN YOUR PICTURE IS FINISHED. THE LEVEL CHOOSES PICTURES WITH BIGGER OR SMALLER SPACES.",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "COLOURING";
  spec.levels[0] = "BIG SPACES";
  spec.levels[1] = "MEDIUM";
  spec.levels[2] = "SMALL SPACES";
  spec.howTo = kHowTo;
  spec.howToCount = 3;
  spec.levelSlot = 9;
  spec.picture = 25;  // the unicorn
  return spec;
}();

constexpr fui::ActionId kActionShade = kidsui::ActionGame;
constexpr fui::ActionId kActionDone = kidsui::ActionGame + 1;

fui::Paint paintFor(const uint8_t shade) {
  switch (shade) {
    case colouring::Light:
      return fui::Paint::dither(fui::Color::LightGray);
    case colouring::Dark:
      return fui::Paint::dither(fui::Color::DarkGray);
    case colouring::Black:
      return fui::Paint::solid(fui::Color::Black);
    default:
      return fui::Paint::solid(fui::Color::White);
  }
}

}  // namespace

std::unique_ptr<Activity> ColouringActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<ColouringActivity>(renderer, mappedInput);
}

const kids::Spec& ColouringActivity::spec() const { return kSpec; }

void ColouringActivity::newGame() {
  const int picture = colouring::pictureFor(level, pages++);
  colouring::start(game, picture);
  kidsart::decodeBig(picture, bits);
}

const char* ColouringActivity::soloHeadline() const {
  const char* name = kidsart::bigLabel(game.picture);
  std::snprintf(headline, sizeof(headline), "WHAT A LOVELY %s!", name);
  return headline;
}

fui::Rect ColouringActivity::pageRect(const fui::Rect& area) const {
  const int side = area.width < area.height ? area.width : area.height;
  return fui::makeRect(static_cast<int16_t>(area.x + (area.width - side) / 2),
                       static_cast<int16_t>(area.y + (area.height - side) / 2), static_cast<int16_t>(side),
                       static_cast<int16_t>(side));
}

void ColouringActivity::onSideKey(const bool forward) {
  game.brush = static_cast<uint8_t>((game.brush + (forward ? 1 : colouring::ShadeCount - 1)) % colouring::ShadeCount);
  requestUpdate();
}

void ColouringActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  if (event.action == kActionShade) {
    game.brush = static_cast<uint8_t>(event.value);
    requestUpdate();
    return;
  }
  if (event.action == kActionDone) {
    game.done = 1;
    changed();
    return;
  }
  const int side = page.width < 1 ? 1 : page.width;
  const int px = (x - page.x) * kidsart::kBigSide / side;
  const int py = (y - page.y) * kidsart::kBigSide / side;
  if (px < 0 || py < 0 || px >= kidsart::kBigSide || py >= kidsart::kBigSide) return;
  if (colouring::paint(game, bits, px, py, mask)) changed();
}

void ColouringActivity::drawPage(toybox::Screen& screen, const fui::Rect& area) {
  const fui::Rect square = pageRect(area);
  const int side = square.width;
  for (int i = 0; i < game.count; ++i) {
    const colouring::Fill& fill = game.fills[i];
    if (!colouring::region(bits, fill.x, fill.y, mask)) continue;
    const fui::Paint paint = paintFor(fill.shade);
    for (int py = 0; py < kidsart::kBigSide; ++py) {
      const int y0 = square.y + py * side / kidsart::kBigSide;
      const int y1 = square.y + (py + 1) * side / kidsart::kBigSide;
      int px = 0;
      while (px < kidsart::kBigSide) {
        if (!colouring::maskAt(mask, px, py)) {
          ++px;
          continue;
        }
        const int start = px;
        while (px < kidsart::kBigSide && colouring::maskAt(mask, px, py)) ++px;
        const int x0 = square.x + start * side / kidsart::kBigSide;
        const int x1 = square.x + px * side / kidsart::kBigSide;
        screen.target().fill(fui::makeRect(static_cast<int16_t>(x0), static_cast<int16_t>(y0),
                                           static_cast<int16_t>(x1 - x0), static_cast<int16_t>(y1 - y0)),
                             paint);
      }
    }
  }
  kidsui::picture(screen, square, bits, kidsart::kBigSide, kidsart::kBigSide);
}

void ColouringActivity::buildPlay(toybox::Screen& screen) {
  kidsui::playChrome(screen, "COLOURING", kidsart::bigLabel(game.picture));

  // The palette: four swatches and DONE, along the bottom.
  const fui::Rect band = screen.takeBottom(64, toybox::kGutter);
  const int swatch = 64;
  const int gap = 12;
  for (int s = 0; s < colouring::ShadeCount; ++s) {
    const fui::Rect r = fui::makeRect(static_cast<int16_t>(band.x + s * (swatch + gap)), band.y,
                                      static_cast<int16_t>(swatch), static_cast<int16_t>(swatch));
    screen.target().fill(r, paintFor(static_cast<uint8_t>(s)));
    screen.target().stroke(r, fui::Paint::solid(fui::Color::Black), game.brush == s ? 6 : 2);
    screen.frame().hit(r, kActionShade, static_cast<int16_t>(s));
  }
  fui::ButtonProps done;
  done.label = "DONE";
  done.action = kActionDone;
  const int doneX = band.x + colouring::ShadeCount * (swatch + gap);
  screen.button(done, fui::makeRect(static_cast<int16_t>(doneX), static_cast<int16_t>(band.y + 6),
                                    static_cast<int16_t>(band.x + band.width - doneX), toybox::kPillHeight));

  page = pageRect(screen.body());
  drawPage(screen, screen.body());
}
