#include "SlidingActivity.h"

#include <Memory.h>

#include <cstdio>

#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

const char* const kHowTo[] = {
    "THE PICTURE HAS BEEN CUT INTO SQUARES AND MIXED UP, AND ONE SQUARE IS MISSING.",
    "TAP A SQUARE NEXT TO THE EMPTY SPACE AND IT SLIDES IN. TAP FURTHER ALONG THE SAME ROW TO SLIDE SEVERAL.",
    "PUT THE PICTURE BACK TOGETHER, WITH THE SPACE IN THE BOTTOM CORNER. THE LITTLE PICTURE SHOWS HOW IT GOES.",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "SLIDING PICTURE";
  spec.levels[0] = "3 BY 3";
  spec.levels[1] = "4 BY 4";
  spec.levels[2] = "5 BY 5";
  spec.howTo = kHowTo;
  spec.howToCount = 3;
  spec.levelSlot = 10;
  spec.picture = 9;  // the monkey
  return spec;
}();

}  // namespace

std::unique_ptr<Activity> SlidingActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<SlidingActivity>(renderer, mappedInput);
}

const kids::Spec& SlidingActivity::spec() const { return kSpec; }

void SlidingActivity::newGame() {
  int picture = rng.below(kidsart::bigCount());
  if (picture == lastPicture) picture = (picture + 1) % kidsart::bigCount();
  lastPicture = picture;
  sliding::start(game, level, rng, picture);
  kidsart::decodeBig(picture, bits);
}

fui::Rect SlidingActivity::boardRect(const fui::Rect& area) const {
  const int side = game.side < 1 ? 1 : game.side;
  int span = area.width < area.height ? area.width : area.height;
  span -= span % side;
  return fui::makeRect(static_cast<int16_t>(area.x + (area.width - span) / 2),
                       static_cast<int16_t>(area.y + (area.height - span) / 2), static_cast<int16_t>(span),
                       static_cast<int16_t>(span));
}

void SlidingActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  (void)event;
  if (x < board.x || y < board.y || x >= board.x + board.width || y >= board.y + board.height) return;
  const int cell = board.width / game.side;
  const int at = (y - board.y) / cell * game.side + (x - board.x) / cell;
  if (sliding::move(game, at)) changed();
}

void SlidingActivity::drawBoard(toybox::Screen& screen, const fui::Rect& area, const bool whole) {
  const int side = game.side;
  const int cell = area.width / side;
  const fui::Paint ink = fui::Paint::solid(fui::Color::Black);
  for (int place = 0; place < side * side; ++place) {
    const fui::Rect r = fui::makeRect(static_cast<int16_t>(area.x + place % side * cell),
                                      static_cast<int16_t>(area.y + place / side * cell), static_cast<int16_t>(cell),
                                      static_cast<int16_t>(cell));
    const uint8_t which = whole ? (place == side * side - 1 ? sliding::kGap : place) : game.tile[place];
    if (which == sliding::kGap && !whole) {
      screen.target().fill(r, fui::Paint::dither(fui::Color::DarkGray));
      continue;
    }
    // Cut the piece out of the picture: rows [y0, y1), columns [x0, x1).
    const int piece_ = whole && which == sliding::kGap ? side * side - 1 : which;
    const int x0 = piece_ % side * kidsart::kBigSide / side;
    const int x1 = (piece_ % side + 1) * kidsart::kBigSide / side;
    const int y0 = piece_ / side * kidsart::kBigSide / side;
    const int y1 = (piece_ / side + 1) * kidsart::kBigSide / side;
    const int w = x1 - x0;
    const int h = y1 - y0;
    const int stride = (w + 7) / 8;
    for (int i = 0; i < stride * h && i < static_cast<int>(sizeof(piece)); ++i) piece[i] = 0;
    for (int py = 0; py < h; ++py) {
      for (int px = 0; px < w; ++px) {
        if (kidsart::inkAt(bits, x0 + px, y0 + py))
          piece[py * stride + px / 8] |= static_cast<uint8_t>(0x80 >> (px & 7));
      }
    }
    screen.target().fill(r, fui::Paint::solid(fui::Color::White));
    kidsui::picture(screen, r, piece, w, h);
    if (!whole) screen.target().stroke(r, ink, 2);
  }
  screen.target().stroke(area, ink, 3);
}

void SlidingActivity::buildPlay(toybox::Screen& screen) {
  char right[24];
  std::snprintf(right, sizeof(right), "%d MOVES", game.moves);
  kidsui::playChrome(screen, "SLIDING PICTURE", right);
  // The little picture of how it should look, above the puzzle.
  const fui::Rect top = screen.takeTop(120, toybox::kGutter);
  const fui::Rect guide = fui::makeRect(top.x, top.y, 120, 120);
  kidsui::picture(screen, guide, bits, kidsart::kBigSide, kidsart::kBigSide);
  screen.target().stroke(guide, fui::Paint::solid(fui::Color::Black), 2);
  kidsui::line(screen,
               fui::makeRect(static_cast<int16_t>(top.x + 136), static_cast<int16_t>(top.y + 30),
                             static_cast<int16_t>(top.width - 136), 60),
               "MAKE IT LOOK LIKE THIS", toybox::kUiFont, fui::TextAlign::Left, 2);
  board = boardRect(screen.body());
  drawBoard(screen, board, false);
}

void SlidingActivity::drawResult(toybox::Screen& screen, const fui::Rect& area) {
  kidsui::picture(screen, boardRect(area), bits, kidsart::kBigSide, kidsart::kBigSide);
}

void SlidingActivity::resultLine(char* out, const size_t size) const {
  std::snprintf(out, size, "THE %s, IN %d MOVES", kidsart::bigLabel(game.picture), game.moves);
}
