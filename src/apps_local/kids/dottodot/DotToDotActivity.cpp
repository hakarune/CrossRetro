#include "DotToDotActivity.h"

#include <Memory.h>

#include <cstdio>

#include "../../ui/Toybox.h"
#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

const char* const kHowTo[] = {
    "TAP THE DOTS IN ORDER: 1, THEN 2, THEN 3. THE NEXT DOT HAS A BIG RING ROUND IT.",
    "A LINE JOINS EACH DOT TO THE LAST ONE. JOIN THEM ALL AND SEE WHAT THE PICTURE IS!",
    "THE LEVEL SETS HOW MANY DOTS THERE ARE: 10, 20 OR 40.",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "DOT TO DOT";
  spec.levels[0] = "10 DOTS";
  spec.levels[1] = "20 DOTS";
  spec.levels[2] = "40 DOTS";
  spec.howTo = kHowTo;
  spec.howToCount = 3;
  spec.levelSlot = 8;
  spec.picture = 29;  // the star
  return spec;
}();

}  // namespace

std::unique_ptr<Activity> DotToDotActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<DotToDotActivity>(renderer, mappedInput);
}

const kids::Spec& DotToDotActivity::spec() const { return kSpec; }

void DotToDotActivity::newGame() {
  // A different picture from the last one.
  int picture = rng.below(kidsart::bigCount());
  if (picture == lastPicture) picture = (picture + 1) % kidsart::bigCount();
  lastPicture = picture;
  dottodot::start(game, level, picture);
  kidsart::decodeBig(picture, bits);
}

const char* DotToDotActivity::soloHeadline() const {
  const char* name = kidsart::bigLabel(game.picture);
  std::snprintf(headline, sizeof(headline), "IT'S %s %s!", kidsui::article(name), name);
  return headline;
}

fui::Rect DotToDotActivity::pageRect(const fui::Rect& area) const {
  const int side = area.width < area.height ? area.width : area.height;
  return fui::makeRect(static_cast<int16_t>(area.x + (area.width - side) / 2),
                       static_cast<int16_t>(area.y + (area.height - side) / 2), static_cast<int16_t>(side),
                       static_cast<int16_t>(side));
}

void DotToDotActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  (void)event;
  const int side = page.width < 1 ? 1 : page.width;
  // A finger's reach, in picture pixels: about 40 screen pixels.
  const int reach = 40 * kidsart::kBigSide / side;
  if (dottodot::tap(game, (x - page.x) * kidsart::kBigSide / side, (y - page.y) * kidsart::kBigSide / side, reach)) {
    changed();
  }
}

void DotToDotActivity::drawPage(toybox::Screen& screen, const fui::Rect& area) {
  const fui::Rect square = pageRect(area);
  const int side = square.width;
  auto sx = [&](const int px) { return square.x + px * side / kidsart::kBigSide; };
  auto sy = [&](const int py) { return square.y + py * side / kidsart::kBigSide; };

  if (game.done) {
    kidsui::picture(screen, square, bits, kidsart::kBigSide, kidsart::kBigSide);
  }
  const int n = dottodot::dotCount(game);
  // The lines joined so far, and the closing one once it is finished.
  const int joined = game.done ? n : game.next;
  for (int i = 1; i < joined + (game.done ? 1 : 0); ++i) {
    int x0 = 0;
    int y0 = 0;
    int x1 = 0;
    int y1 = 0;
    dottodot::dotAt(game, i - 1, x0, y0);
    dottodot::dotAt(game, i, x1, y1);
    kidsui::stroke(screen, sx(x0), sy(y0), sx(x1), sy(y1), 4);
  }
  if (game.done) return;
  for (int i = 0; i < n; ++i) {
    int px = 0;
    int py = 0;
    dottodot::dotAt(game, i, px, py);
    const int x = sx(px);
    const int y = sy(py);
    if (i == game.next) {
      toybox::ring(screen, static_cast<int16_t>(x), static_cast<int16_t>(y), 14, 4, fui::Color::Black,
                   fui::Color::White);
    }
    toybox::disc(screen, static_cast<int16_t>(x), static_cast<int16_t>(y), static_cast<int16_t>(i < game.next ? 5 : 6),
                 fui::Color::Black);
    // The number sits outside the picture's middle, away from the line.
    char label[12];
    std::snprintf(label, sizeof(label), "%d", i + 1);
    const int cx = square.x + side / 2;
    const int cy = square.y + side / 2;
    const int lx = x + (x >= cx ? 8 : -36);
    const int ly = y + (y >= cy ? 4 : -26);
    kidsui::line(screen, fui::makeRect(static_cast<int16_t>(lx), static_cast<int16_t>(ly), 28, 22), label,
                 toybox::kTileFont, x >= cx ? fui::TextAlign::Left : fui::TextAlign::Right);
  }
}

void DotToDotActivity::buildPlay(toybox::Screen& screen) {
  char right[24];
  std::snprintf(right, sizeof(right), "%d/%d", game.next, dottodot::dotCount(game));
  kidsui::playChrome(screen, "DOT TO DOT", right);
  char help[40];
  std::snprintf(help, sizeof(help), "TAP DOT NUMBER %d", game.next + 1);
  kidsui::statusPill(screen, help);
  page = pageRect(screen.body());
  drawPage(screen, screen.body());
}
