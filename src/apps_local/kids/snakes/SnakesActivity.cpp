#include "SnakesActivity.h"

#include <Memory.h>

#include <cstdio>

#include "../../ui/Toybox.h"
#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

const char* const kHowTo[] = {
    "TAP TO ROLL THE DIE, AND YOUR COUNTER MOVES THAT MANY SQUARES.",
    "LAND AT THE BOTTOM OF A LADDER AND YOU CLIMB UP IT. LAND ON A SNAKE'S HEAD AND YOU SLIDE DOWN TO ITS TAIL.",
    "THE FIRST ONE TO THE TOP SQUARE WINS. THE LEVEL SETS HOW BIG THE BOARD IS.",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "SNAKES & LADDERS";
  spec.levels[0] = "SMALL";
  spec.levels[1] = "MEDIUM";
  spec.levels[2] = "BIG";
  spec.howTo = kHowTo;
  spec.howToCount = 3;
  spec.vsDevice = true;
  spec.pass = true;
  spec.nearby = true;
  spec.linkId = linkplay::GameId::SnakesLadders;
  spec.levelSlot = 4;
  spec.picture = 19;  // the snake
  return spec;
}();

constexpr fui::ActionId kActionRoll = kidsui::ActionGame;

// The centre of square `n` (1-based), snaking up from the bottom left.
void centre(const fui::Rect& board, const int side, const int n, int& x, int& y) {
  const int cell = board.width / side;
  const int i = n - 1;
  const int row = i / side;
  const int inRow = i % side;
  const int col = row % 2 == 0 ? inRow : side - 1 - inRow;
  x = board.x + col * cell + cell / 2;
  y = board.y + (side - 1 - row) * cell + cell / 2;
}

void ladder(toybox::Screen& screen, const int x0, const int y0, const int x1, const int y1, const int cell) {
  // Two rails a third of a cell apart, rungs every so often.
  const int dx = x1 - x0;
  const int dy = y1 - y0;
  int length = 0;
  for (int i = 0; i * i < dx * dx + dy * dy; ++i) length = i;
  if (length == 0) return;
  const int off = cell / 6;
  const int nx = -dy * off / length;
  const int ny = dx * off / length;
  kidsui::stroke(screen, x0 + nx, y0 + ny, x1 + nx, y1 + ny, 3);
  kidsui::stroke(screen, x0 - nx, y0 - ny, x1 - nx, y1 - ny, 3);
  const int rungs = length / (cell / 3) + 1;
  for (int r = 1; r < rungs; ++r) {
    const int px = x0 + dx * r / rungs;
    const int py = y0 + dy * r / rungs;
    kidsui::stroke(screen, px + nx, py + ny, px - nx, py - ny, 3);
  }
}

void snake(toybox::Screen& screen, const int hx, const int hy, const int tx, const int ty, const int cell) {
  // A thick wavy body from head to tail, and a head with two eyes.
  const int dx = tx - hx;
  const int dy = ty - hy;
  int length = 0;
  for (int i = 0; i * i < dx * dx + dy * dy; ++i) length = i;
  if (length == 0) return;
  static const int kWave[8] = {0, 7, 10, 7, 0, -7, -10, -7};
  const int steps = length / 6 + 2;
  int px = hx;
  int py = hy;
  const int amp = cell / 4;
  for (int s = 1; s <= steps; ++s) {
    const int w = kWave[s % 8] * amp / 10;
    const int x = hx + dx * s / steps + (-dy * w) / length;
    const int y = hy + dy * s / steps + (dx * w) / length;
    const int weight = 9 - 5 * s / steps;
    kidsui::stroke(screen, px, py, x, y, weight);
    px = x;
    py = y;
  }
  const int r = cell / 5 < 7 ? 7 : cell / 5;
  toybox::disc(screen, static_cast<int16_t>(hx), static_cast<int16_t>(hy), static_cast<int16_t>(r), fui::Color::Black);
  toybox::disc(screen, static_cast<int16_t>(hx - r / 3), static_cast<int16_t>(hy - r / 4),
               static_cast<int16_t>(r / 4 < 2 ? 2 : r / 4), fui::Color::White);
  toybox::disc(screen, static_cast<int16_t>(hx + r / 3), static_cast<int16_t>(hy - r / 4),
               static_cast<int16_t>(r / 4 < 2 ? 2 : r / 4), fui::Color::White);
}

void dieFace(toybox::Screen& screen, const fui::Rect& box, const int value) {
  const fui::Paint ink = fui::Paint::solid(fui::Color::Black);
  screen.target().fill(box, fui::Paint::solid(fui::Color::White));
  screen.target().stroke(box, ink, 3);
  static const int kPips[7][6][2] = {
      {},
      {{2, 2}},
      {{1, 1}, {3, 3}},
      {{1, 1}, {2, 2}, {3, 3}},
      {{1, 1}, {3, 1}, {1, 3}, {3, 3}},
      {{1, 1}, {3, 1}, {2, 2}, {1, 3}, {3, 3}},
      {{1, 1}, {3, 1}, {1, 2}, {3, 2}, {1, 3}, {3, 3}},
  };
  if (value < 1 || value > 6) return;
  for (int i = 0; i < value; ++i) {
    toybox::disc(screen, static_cast<int16_t>(box.x + box.width * kPips[value][i][0] / 4),
                 static_cast<int16_t>(box.y + box.height * kPips[value][i][1] / 4),
                 static_cast<int16_t>(box.width / 11), fui::Color::Black);
  }
}

}  // namespace

std::unique_ptr<Activity> SnakesActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<SnakesActivity>(renderer, mappedInput);
}

const kids::Spec& SnakesActivity::spec() const { return kSpec; }

bool SnakesActivity::autoStepDue() const {
  return mode == kids::Mode::Device && game.dealt != 0 && !snakes::over(game) && game.turn == 1;
}

void SnakesActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  (void)x;
  (void)y;
  if (event.action != kActionRoll) return;
  if (snakes::roll(game)) changed();
}

void SnakesActivity::drawBoard(toybox::Screen& screen, const fui::Rect& area) {
  const int side = game.side < 1 ? 6 : game.side;
  const int span = area.width < area.height ? area.width : area.height;
  const int cell = span / side;
  const fui::Rect board = fui::makeRect(static_cast<int16_t>(area.x + (area.width - cell * side) / 2),
                                        static_cast<int16_t>(area.y + (area.height - cell * side) / 2),
                                        static_cast<int16_t>(cell * side), static_cast<int16_t>(cell * side));
  const fui::Paint ink = fui::Paint::solid(fui::Color::Black);
  // A chequer of white and the lightest grey, so a row reads as a row.
  for (int n = 1; n <= side * side; ++n) {
    int cx = 0;
    int cy = 0;
    centre(board, side, n, cx, cy);
    const fui::Rect square = fui::makeRect(static_cast<int16_t>(cx - cell / 2), static_cast<int16_t>(cy - cell / 2),
                                           static_cast<int16_t>(cell), static_cast<int16_t>(cell));
    if (n % 2 == 0) screen.target().fill(square, fui::Paint::dither(fui::Color::LightGray));
    char number[12];
    std::snprintf(number, sizeof(number), "%d", n);
    kidsui::line(screen,
                 fui::makeRect(static_cast<int16_t>(square.x + 3), static_cast<int16_t>(square.y + 1),
                               static_cast<int16_t>(cell - 6), 20),
                 number, toybox::kTileFont, fui::TextAlign::Left);
  }
  screen.target().stroke(board, ink, 4);

  int count = 0;
  const snakes::Jump* list = snakes::jumps(side, count);
  for (int i = 0; i < count; ++i) {
    int x0 = 0;
    int y0 = 0;
    int x1 = 0;
    int y1 = 0;
    centre(board, side, list[i].from, x0, y0);
    centre(board, side, list[i].to, x1, y1);
    if (list[i].to > list[i].from) {
      ladder(screen, x0, y0, x1, y1, cell);
    } else {
      snake(screen, x0, y0, x1, y1, cell);
    }
  }

  // The counters: seat 0 a solid disc, seat 1 a ring, side by side on a shared
  // square. Off the board they wait below square 1.
  for (int seat = 0; seat < 2; ++seat) {
    int x = 0;
    int y = 0;
    if (game.at[seat] == 0) {
      centre(board, side, 1, x, y);
      y += cell / 2 + 16;
    } else {
      centre(board, side, game.at[seat], x, y);
    }
    x += seat == 0 ? -cell / 5 : cell / 5;
    const int r = cell / 4 < 9 ? 9 : cell / 4;
    if (seat == 0) {
      toybox::ring(screen, static_cast<int16_t>(x), static_cast<int16_t>(y), static_cast<int16_t>(r), 3,
                   fui::Color::White, fui::Color::Black);
    } else {
      toybox::ring(screen, static_cast<int16_t>(x), static_cast<int16_t>(y), static_cast<int16_t>(r), 5,
                   fui::Color::Black, fui::Color::White);
    }
  }
}

void SnakesActivity::buildPlay(toybox::Screen& screen) {
  kidsui::playChrome(screen, "SNAKES & LADDERS");
  if (canAct()) {
    kidsui::actionPill(screen, "ROLL THE DIE", kActionRoll);
  } else {
    char status[40];
    std::snprintf(status, sizeof(status), "%s",
                  mode == kids::Mode::Device ? "THE DEVICE IS ROLLING" : "THE OTHER PLAYER'S TURN");
    kidsui::statusPill(screen, status);
  }

  // The last roll, with who rolled it and what happened.
  const fui::Rect news = screen.takeTop(64, toybox::kGutter);
  if (game.lastRoll > 0) {
    dieFace(screen, fui::makeRect(news.x, news.y, 60, 60), game.lastRoll);
    char said[80];
    const char* what = "";
    switch (static_cast<snakes::What>(game.lastWhat)) {
      case snakes::What::Ladder:
        what = " UP A LADDER!";
        break;
      case snakes::What::Snake:
        what = " DOWN A SNAKE!";
        break;
      case snakes::What::Home:
        what = " TO THE TOP!";
        break;
      default:
        break;
    }
    std::snprintf(said, sizeof(said), "%s ROLLED %d%s", seatName(game.lastSeat), game.lastRoll, what);
    kidsui::line(screen,
                 fui::makeRect(static_cast<int16_t>(news.x + 72), static_cast<int16_t>(news.y + 4),
                               static_cast<int16_t>(news.width - 72), 56),
                 said, toybox::kUiFont, fui::TextAlign::Left, 2);
  }
  char legend[64];
  std::snprintf(legend, sizeof(legend), "SOLID: %s    RING: %s", seatName(0), seatName(1));
  kidsui::line(screen, screen.takeBottom(26, toybox::kGutter), legend, toybox::kTileFont);
  const fui::Rect body = screen.body();
  drawBoard(screen, body);
  if (canAct()) screen.frame().hit(body, kActionRoll, 0);
}
