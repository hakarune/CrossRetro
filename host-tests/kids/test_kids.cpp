// The kids games' rules, art and screens, with no device.
//
//   host-tests/kids/run.sh            the checks
//   host-tests/kids/run.sh <dir>      the checks, then every screen drawn into
//                                     <dir> as a PGM, to look at

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "FreeInkUIDisplayTarget.h"
#include "KidsArt.h"
#include "KidsCommon.h"
#include "KidsScreens.h"
#include "colouring/ColouringCore.h"
#include "dots/DotsCore.h"
#include "dottodot/DotToDotCore.h"
#include "gofish/GoFishCore.h"
#include "jigsaw/JigsawCore.h"
#include "lights/LightsCore.h"
#include "maze/MazeCore.h"
#include "memory/MemoryCore.h"
#include "nim/NimCore.h"
#include "oldmaid/OldMaidCore.h"
#include "snakes/SnakesCore.h"
#include "war/WarCore.h"

namespace fui = freeink::ui;

namespace {

int checks = 0;
int failures = 0;

#define CHECK(cond)                                               \
  do {                                                            \
    ++checks;                                                     \
    if (!(cond)) {                                                \
      ++failures;                                                 \
      std::printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); \
    }                                                             \
  } while (0)

// --- art ----------------------------------------------------------------------

void testArt() {
  CHECK(kidsart::cardCount() >= 30);
  for (int i = 0; i < kidsart::cardCount(); ++i) {
    CHECK(kidsart::cardBits(i) != nullptr);
    CHECK(std::strlen(kidsart::cardLabel(i)) > 0);
  }
  CHECK(kidsart::cardBits(kidsart::cardCount()) == nullptr);
  CHECK(kidsart::oldMaidBits() != nullptr);
  static uint8_t big[kidsart::kBigBytes];
  CHECK(kidsart::bigCount() >= 10);
  for (int i = 0; i < kidsart::bigCount(); ++i) {
    CHECK(kidsart::decodeBig(i, big));
    int ink = 0;
    for (int y = 0; y < kidsart::kBigSide; ++y) {
      for (int x = 0; x < kidsart::kBigSide; ++x) ink += kidsart::inkAt(big, x, y) ? 1 : 0;
    }
    // A picture, not a blank page and not a black one.
    CHECK(ink > 2000 && ink < 30000);
    const uint8_t* dots = kidsart::bigDots(i);
    for (int d = 0; d < kidsart::kDots * 2; ++d) CHECK(dots[d] < kidsart::kBigSide);
  }
  CHECK(!kidsart::decodeBig(kidsart::bigCount(), big));
}

// --- memory -------------------------------------------------------------------

void testMemoryDeal() {
  kids::Rng rng;
  rng.seed(7);
  for (int l = 0; l < 3; ++l) {
    memory::Game game;
    memory::deal(game, static_cast<kids::Level>(l), rng);
    CHECK(game.count == game.columns * game.rows);
    CHECK(game.count % 2 == 0 && game.count <= memory::kMaxCards);
    int seen[64] = {};
    for (int i = 0; i < game.count; ++i) ++seen[game.face[i]];
    for (int p = 0; p < 64; ++p) CHECK(seen[p] == 0 || seen[p] == 2);
    CHECK(memory::plausible(game));
    CHECK(!memory::over(game));
  }
  memory::Game undealt;
  CHECK(!memory::over(undealt));
  CHECK(memory::plausible(undealt));
}

void testMemoryTurns() {
  kids::Rng rng;
  rng.seed(11);
  memory::Game game;
  memory::deal(game, kids::Level::Easy, rng);
  // Find a pair and a non-pair.
  int a = 0;
  int b = -1;
  int c = -1;
  for (int i = 1; i < game.count; ++i) {
    if (game.face[i] == game.face[a] && b < 0) b = i;
    if (game.face[i] != game.face[a] && c < 0) c = i;
  }
  CHECK(memory::flip(game, a) == memory::Flip::First);
  CHECK(memory::flip(game, a) == memory::Flip::Refused);
  CHECK(memory::flip(game, c) == memory::Flip::Miss);
  CHECK(game.turn == 1);
  CHECK(memory::isPeek(game, a) && memory::isPeek(game, c));
  CHECK(memory::flip(game, a) == memory::Flip::First);
  CHECK(!memory::isPeek(game, c));
  CHECK(memory::flip(game, b) == memory::Flip::Match);
  CHECK(game.turn == 1);
  CHECK(game.pairs[1] == 1);
  CHECK(memory::flip(game, a) == memory::Flip::Refused);
  CHECK(game.taken[a] == 2 && game.taken[b] == 2);

  memory::Game corrupt = game;
  corrupt.face[0] = 200;
  CHECK(!memory::plausible(corrupt));
  corrupt = game;
  corrupt.up[0] = 40;
  CHECK(!memory::plausible(corrupt));
}

// Two brains play; returns seat 1's share of games won, in per cent.
int memoryBrainWins(const kids::Level first, const kids::Level second, const int games) {
  kids::Rng rng;
  rng.seed(1234);
  int won = 0;
  for (int g = 0; g < games; ++g) {
    memory::Game game;
    memory::deal(game, kids::Level::Normal, rng);
    memory::Brain brains[2];
    const kids::Level levels[2] = {first, second};
    int guard = 0;
    while (!memory::over(game) && guard++ < 2000) {
      const int seat = game.turn;
      const int at = brains[seat].choose(game, rng);
      if (memory::flip(game, at) == memory::Flip::Refused) break;
      for (int s = 0; s < 2; ++s) brains[s].see(game, at, levels[s], rng);
    }
    CHECK(memory::over(game));
    if (memory::winner(game) == 1) ++won;
  }
  return won * 100 / games;
}

void testMemoryLevels() {
  // Against the same NORMAL child, a stronger device wins more.
  const int easy = memoryBrainWins(kids::Level::Normal, kids::Level::Easy, 400);
  const int normal = memoryBrainWins(kids::Level::Normal, kids::Level::Normal, 400);
  const int hard = memoryBrainWins(kids::Level::Normal, kids::Level::Hard, 400);
  std::printf("memory: the device wins %d%% / %d%% / %d%% against a middling player\n", easy, normal, hard);
  CHECK(easy + 10 < normal);
  CHECK(normal + 10 < hard);
}

// --- Go Fish ----------------------------------------------------------------------

// Two brains play Go Fish; returns seat 1's share of games won, in per cent.
int goFishBrainWins(const kids::Level first, const kids::Level second, const int games) {
  kids::Rng rng;
  rng.seed(99);
  int won = 0;
  for (int g = 0; g < games; ++g) {
    gofish::Game game;
    gofish::deal(game, rng);
    CHECK(gofish::plausible(game));
    gofish::Brain brains[2];
    const kids::Level levels[2] = {first, second};
    int guard = 0;
    while (!gofish::over(game) && guard++ < 500) {
      const int seat = game.turn;
      const int rank = brains[seat].choose(game, seat, levels[seat], rng);
      if (rank < 0 || !gofish::ask(game, rank)) {
        CHECK(gofish::handSize(game, seat) == 0);
        break;
      }
      for (int s = 0; s < 2; ++s) brains[s].watch(game, s, levels[s], rng);
      CHECK(gofish::plausible(game));
    }
    CHECK(gofish::over(game));
    CHECK(game.pairs[0] + game.pairs[1] == gofish::kRanks * 2);
    if (gofish::winner(game) == 1) ++won;
  }
  return won * 100 / games;
}

void testGoFish() {
  const int easy = goFishBrainWins(kids::Level::Normal, kids::Level::Easy, 2000);
  const int hard = goFishBrainWins(kids::Level::Normal, kids::Level::Hard, 2000);
  std::printf("go fish: the device wins %d%% (easy) / %d%% (hard) against a middling player\n", easy, hard);
  // Go Fish is mostly luck: memory is worth a few games in a hundred.
  CHECK(easy + 2 < hard);
}

// --- Old Maid ---------------------------------------------------------------------

void testOldMaid() {
  kids::Rng rng;
  rng.seed(7);
  const kids::Level levels[3] = {kids::Level::Easy, kids::Level::Normal, kids::Level::Hard};
  int maidWins[2] = {};
  for (int g = 0; g < 600; ++g) {
    oldmaid::Game game;
    oldmaid::deal(game, levels[g % 3], rng);
    CHECK(oldmaid::plausible(game));
    CHECK(game.pairsInDeck == oldmaid::pairsFor(levels[g % 3]));
    int guard = 0;
    while (!oldmaid::over(game) && guard++ < 400) {
      const int other = 1 - game.turn;
      CHECK(game.count[other] > 0);
      if (!oldmaid::take(game, rng.below(game.count[other]), rng)) break;
      CHECK(oldmaid::plausible(game));
    }
    CHECK(oldmaid::over(game));
    CHECK(oldmaid::cardsLeft(game) == 1);
    CHECK(oldmaid::holderOfMaid(game) >= 0);
    const int w = oldmaid::winner(game);
    CHECK(w == 0 || w == 1);
    if (w >= 0) ++maidWins[w];
  }
  // Pure luck: neither seat should win nearly every game.
  CHECK(maidWins[0] > 150 && maidWins[1] > 150);
}

// --- War ----------------------------------------------------------------------------

void testWar() {
  kids::Rng rng;
  rng.seed(5);
  const kids::Level levels[3] = {kids::Level::Easy, kids::Level::Normal, kids::Level::Hard};
  int wars = 0;
  for (int g = 0; g < 300; ++g) {
    war::Game game;
    const kids::Level level = levels[g % 3];
    war::deal(game, level, rng);
    const int cards = war::lengthFor(level).cards;
    CHECK(game.count[0] + game.count[1] == cards);
    int guard = 0;
    while (!war::over(game) && guard++ < 2000) {
      CHECK(war::flip(game));
      if (game.lastResult == static_cast<uint8_t>(war::Result::War)) ++wars;
      CHECK(war::total(game, 0) + war::total(game, 1) == cards);
      CHECK(war::plausible(game));
    }
    CHECK(war::over(game));
    CHECK(game.battles <= game.battleCap);
  }
  CHECK(wars > 0);
}

// --- Snakes & Ladders -----------------------------------------------------------

void testSnakes() {
  const kids::Level levels[3] = {kids::Level::Easy, kids::Level::Normal, kids::Level::Hard};
  for (const kids::Level level : levels) {
    const int side = snakes::sideFor(level);
    int count = 0;
    const snakes::Jump* jumps = snakes::jumps(side, count);
    bool from[101] = {};
    for (int i = 0; i < count; ++i) {
      CHECK(jumps[i].from > 1 && jumps[i].from < side * side);
      CHECK(jumps[i].to >= 1 && jumps[i].to < side * side);
      CHECK(!from[jumps[i].from]);
      from[jumps[i].from] = true;
    }
    // No jump lands on another jump's start.
    for (int i = 0; i < count; ++i) CHECK(!from[jumps[i].to]);
  }
  kids::Rng rng;
  rng.seed(11);
  long rolls = 0;
  int faces[7] = {};
  for (int g = 0; g < 300; ++g) {
    snakes::Game game;
    snakes::deal(game, levels[g % 3], rng);
    int guard = 0;
    while (!snakes::over(game) && guard++ < 2000) {
      CHECK(snakes::roll(game));
      ++rolls;
      ++faces[game.lastRoll];
      CHECK(snakes::plausible(game));
    }
    CHECK(snakes::over(game));
    CHECK(game.at[game.won] == snakes::squares(game));
    // A copy rolls the same: both devices agree.
    snakes::Game a;
    snakes::deal(a, kids::Level::Normal, rng);
    snakes::Game b = a;
    for (int i = 0; i < 10; ++i) {
      snakes::roll(a);
      snakes::roll(b);
    }
    CHECK(std::memcmp(&a, &b, sizeof(a)) == 0);
  }
  for (int f = 1; f <= 6; ++f) CHECK(faces[f] * 6 > rolls * 8 / 10 && faces[f] * 6 < rolls * 12 / 10);
}

// --- Dots & Boxes -----------------------------------------------------------------

int dotsBrainWins(const kids::Level first, const kids::Level second, const int games) {
  kids::Rng rng;
  rng.seed(21);
  int won = 0;
  for (int g = 0; g < games; ++g) {
    dots::Game game;
    dots::deal(game, kids::Level::Normal);
    const kids::Level levels[2] = {first, second};
    int guard = 0;
    while (!dots::over(game) && guard++ < 200) {
      const dots::Line line = dots::choose(game, levels[game.turn], rng);
      CHECK(dots::play(game, line) >= 0);
      CHECK(dots::plausible(game));
    }
    CHECK(dots::over(game));
    CHECK(game.score[0] + game.score[1] == 16);
    if (dots::winner(game) == 1) ++won;
  }
  return won * 100 / games;
}

void testDots() {
  dots::Game game;
  dots::deal(game, kids::Level::Easy);
  // Close the top-left box: top, left, right, then bottom.
  CHECK(dots::play(game, dots::Line{1, 0}) == 0);
  CHECK(game.turn == 1);
  CHECK(dots::play(game, dots::Line{2, 0}) == 0);
  CHECK(dots::play(game, dots::Line{2, 1}) == 0);
  CHECK(game.turn == 1);
  CHECK(dots::play(game, dots::Line{1, 3}) == 1);
  CHECK(game.turn == 1 && game.score[1] == 1);
  CHECK(dots::play(game, dots::Line{1, 3}) == -1);
  const int easy = dotsBrainWins(kids::Level::Normal, kids::Level::Easy, 200);
  const int hard = dotsBrainWins(kids::Level::Normal, kids::Level::Hard, 200);
  std::printf("dots: the device wins %d%% (easy) / %d%% (hard) against a middling player\n", easy, hard);
  CHECK(easy + 20 < hard);
}

// --- Nim ----------------------------------------------------------------------------

void testNim() {
  kids::Rng rng;
  rng.seed(3);
  int hardWins = 0;
  int easyWins = 0;
  for (int g = 0; g < 300; ++g) {
    for (int k = 0; k < 2; ++k) {
      nim::Game game;
      nim::deal(game, k == 0 ? kids::Level::Hard : kids::Level::Easy, rng);
      CHECK(nim::nimSum(game) != 0);
      // The device moves first here, so Hard must always win.
      int guard = 0;
      while (!nim::over(game) && guard++ < 100) {
        const kids::Level who = game.turn == 0 ? (k == 0 ? kids::Level::Hard : kids::Level::Easy) : kids::Level::Normal;
        const nim::Move move = nim::choose(game, who, rng);
        CHECK(nim::take(game, move.row, move.n));
        CHECK(nim::plausible(game));
      }
      CHECK(nim::over(game));
      if (nim::winner(game) == 0) ++(k == 0 ? hardWins : easyWins);
    }
  }
  CHECK(hardWins == 300);
  CHECK(easyWins < 250);
  nim::Game game;
  nim::deal(game, kids::Level::Easy, rng);
  CHECK(!nim::take(game, 0, 0));
  CHECK(!nim::take(game, 0, game.count[0] + 1));
  CHECK(!nim::take(game, 9, 1));
}

// --- Mazes ------------------------------------------------------------------------

void testMazes() {
  kids::Rng rng;
  rng.seed(17);
  const kids::Level levels[3] = {kids::Level::Easy, kids::Level::Normal, kids::Level::Hard};
  for (int g = 0; g < 300; ++g) {
    maze::Game game;
    maze::generate(game, levels[g % 3], rng, 0);
    const int n = game.cols * game.rows;
    // A perfect maze: every square reachable, and n - 1 open walls exactly.
    int open = 0;
    for (int y = 0; y < game.rows; ++y) {
      for (int x = 0; x < game.cols; ++x) {
        if (!maze::wall(game, x, y, 1, 0)) ++open;
        if (!maze::wall(game, x, y, 0, 1)) ++open;
      }
    }
    CHECK(open == n - 1);
    const int path = maze::pathLength(game);
    CHECK(path >= game.cols + game.rows - 2);
    CHECK(!maze::solved(game));
  }
  // Walking: no diagonals, no walking through walls.
  maze::Game game;
  maze::generate(game, kids::Level::Easy, rng, 0);
  CHECK(!maze::walk(game, 1, 1));
  CHECK(!maze::walk(game, 0, 0));
  const bool right = !maze::wall(game, 0, 0, 1, 0);
  CHECK(maze::walk(game, right ? 1 : 0, right ? 0 : 1) == true);
}

// --- Dot to Dot -------------------------------------------------------------------

void testDotToDot() {
  const kids::Level levels[3] = {kids::Level::Easy, kids::Level::Normal, kids::Level::Hard};
  const int expect[3] = {10, 20, 40};
  for (int l = 0; l < 3; ++l) {
    for (int p = 0; p < kidsart::bigCount(); ++p) {
      dottodot::Game game;
      dottodot::start(game, levels[l], p);
      CHECK(dottodot::dotCount(game) == expect[l]);
      int x = 0;
      int y = 0;
      dottodot::dotAt(game, 1, x, y);
      // A tap on the wrong dot does nothing.
      int x0 = 0;
      int y0 = 0;
      dottodot::dotAt(game, 0, x0, y0);
      if ((x - x0) * (x - x0) + (y - y0) * (y - y0) > 25) CHECK(!dottodot::tap(game, x, y, 4));
      for (int i = 0; i < dottodot::dotCount(game); ++i) {
        dottodot::dotAt(game, i, x, y);
        CHECK(dottodot::tap(game, x, y, 4));
      }
      CHECK(game.done == 1);
    }
  }
}

// --- Colouring --------------------------------------------------------------------

void testColouring() {
  static uint8_t bits[kidsart::kBigBytes];
  static uint8_t mask[kidsart::kBigBytes];
  colouring::Game game;
  colouring::start(game, 8);
  CHECK(kidsart::decodeBig(8, bits));
  // A tap on ink fills nothing; a tap in the corner fills the background.
  int inkX = -1;
  int inkY = -1;
  for (int i = 0; i < kidsart::kBigSide * kidsart::kBigSide && inkX < 0; ++i) {
    if (kidsart::inkAt(bits, i % kidsart::kBigSide, i / kidsart::kBigSide)) {
      inkX = i % kidsart::kBigSide;
      inkY = i / kidsart::kBigSide;
    }
  }
  CHECK(!colouring::paint(game, bits, inkX, inkY, mask));
  CHECK(colouring::paint(game, bits, 0, 0, mask));
  CHECK(game.count == 1);
  int filled = 0;
  for (int y = 0; y < kidsart::kBigSide; ++y) {
    for (int x = 0; x < kidsart::kBigSide; ++x) {
      if (colouring::maskAt(mask, x, y)) {
        ++filled;
        CHECK(!kidsart::inkAt(bits, x, y));
      }
    }
  }
  CHECK(filled > 4000);
  // The same space again replaces, white rubs out.
  game.brush = colouring::Dark;
  CHECK(colouring::paint(game, bits, 1, 1, mask));
  CHECK(game.count == 1 && game.fills[0].shade == colouring::Dark);
  game.brush = colouring::White;
  CHECK(colouring::paint(game, bits, 2, 0, mask));
  CHECK(game.count == 0);
  // Every picture's every white pixel fills without overflowing the stack:
  // filling from each region's seed covers the whole region.
  for (int p = 0; p < kidsart::bigCount(); ++p) {
    CHECK(kidsart::decodeBig(p, bits));
    static uint8_t covered[kidsart::kBigBytes];
    std::memset(covered, 0, sizeof(covered));
    for (int y = 0; y < kidsart::kBigSide; ++y) {
      for (int x = 0; x < kidsart::kBigSide; ++x) {
        if (kidsart::inkAt(bits, x, y) || colouring::maskAt(covered, x, y)) continue;
        CHECK(colouring::region(bits, x, y, mask));
        for (int i = 0; i < kidsart::kBigBytes; ++i) covered[i] |= mask[i];
        // The region is closed: no white neighbour outside it.
        for (int yy = 0; yy < kidsart::kBigSide; ++yy) {
          for (int xx = 0; xx + 1 < kidsart::kBigSide; ++xx) {
            const bool a = colouring::maskAt(mask, xx, yy);
            const bool b = colouring::maskAt(mask, xx + 1, yy);
            if (a != b) CHECK(kidsart::inkAt(bits, a ? xx + 1 : xx, yy));
          }
        }
      }
    }
  }
  const kids::Level levels[3] = {kids::Level::Easy, kids::Level::Normal, kids::Level::Hard};
  for (const kids::Level level : levels) {
    for (int t = 0; t < 4; ++t) CHECK(colouring::pictureFor(level, t) < kidsart::bigCount());
  }
}

// --- Jigsaw ------------------------------------------------------------------------

void testJigsawPicture() {
  // A wallpaper loses its top and bottom down to 3 by 4, then fills the height.
  jigsaw::Fit f = jigsaw::fit(480, 800, 448, 381);
  CHECK(f.cropW == 480 && f.cropH == 640 && f.cropY == 80 && f.cropX == 0);
  CHECK(f.h == 381 && f.w == 285);
  // A square picture is as tall as the room.
  f = jigsaw::fit(200, 200, 448, 381);
  CHECK(f.w == 381 && f.h == 381 && f.cropW == 200);
  // A wide one loses its sides down to the room's shape.
  f = jigsaw::fit(1600, 900, 448, 381);
  CHECK(f.h == 381 && f.w <= 448 && f.w >= 446 && f.cropX > 0 && f.cropY == 0);
  CHECK(f.cropX + f.cropW <= 1600);

  // Black on the left, white on the right, a mid grey band at the bottom.
  const int sw = 600;
  const int sh = 800;
  static uint8_t gray[600];
  static uint8_t bits[jigsaw::strideFor(jigsaw::kMaxWidth) * jigsaw::kMaxHeight];
  static jigsaw::Shrinker shrinker;
  f = jigsaw::fit(sw, sh, 448, 381);
  int reads = 0;
  CHECK(shrinker.run(
      f,
      [&](const int sy, uint8_t* out) {
        ++reads;
        for (int x = 0; x < sw; ++x) out[x] = sy >= 600 ? 128 : (x < sw / 2 ? 0 : 255);
        return sy >= 0 && sy < sh;
      },
      gray, bits));
  CHECK(reads == f.cropH);
  const int stride = jigsaw::strideFor(f.w);
  int leftInk = 0;
  int rightInk = 0;
  int greyInk = 0;
  int greyAll = 0;
  for (int y = 0; y < f.h; ++y) {
    const int sy = f.cropY + y * f.cropH / f.h;
    for (int x = 0; x < f.w; ++x) {
      const bool ink = jigsaw::inkAt(bits, stride, x, y);
      if (sy >= 600) {
        ++greyAll;
        greyInk += ink ? 1 : 0;
      } else if (x < f.w / 2 - 1) {
        leftInk += ink ? 0 : 1;
      } else if (x > f.w / 2 + 1) {
        rightInk += ink ? 1 : 0;
      }
    }
  }
  CHECK(leftInk == 0 && rightInk == 0);
  CHECK(greyAll > 0 && greyInk * 10 > greyAll * 4 && greyInk * 10 < greyAll * 6);
  // A failed read stops it.
  CHECK(!shrinker.run(f, [](int, uint8_t*) { return false; }, gray, bits));
}

void testJigsawCut() {
  CHECK(jigsaw::piecesFor(kids::Level::Easy) == 6);
  CHECK(jigsaw::piecesFor(kids::Level::Hard) == 24);
  int cols = 0;
  int rows = 0;
  jigsaw::gridFor(6, 285, 381, cols, rows);
  CHECK(cols == 2 && rows == 3);
  jigsaw::gridFor(12, 285, 381, cols, rows);
  CHECK(cols == 3 && rows == 4);
  jigsaw::gridFor(24, 285, 381, cols, rows);
  CHECK(cols == 4 && rows == 6);
  jigsaw::gridFor(24, 448, 300, cols, rows);
  CHECK(cols == 6 && rows == 4);

  kids::Rng rng;
  rng.seed(61);
  const kids::Level levels[3] = {kids::Level::Easy, kids::Level::Normal, kids::Level::Hard};
  const int sizes[4][2] = {{285, 381}, {381, 381}, {448, 381}, {200, 333}};
  static int16_t map[jigsaw::kMaxWidth * jigsaw::kMaxHeight];
  static int stack[jigsaw::kMaxWidth * jigsaw::kMaxHeight];
  for (int g = 0; g < 24; ++g) {
    jigsaw::Game game;
    const int w = sizes[g % 4][0];
    const int h = sizes[g % 4][1];
    jigsaw::start(game, levels[g % 3], rng, w, h);
    const int n = jigsaw::pieceCount(game);
    CHECK(n == jigsaw::piecesFor(levels[g % 3]));
    CHECK(game.trayCount == n && !jigsaw::solved(game));
    bool seen[jigsaw::kMaxPieces] = {};
    for (int i = 0; i < n; ++i) {
      CHECK(game.tray[i] < n && !seen[game.tray[i]]);
      seen[game.tray[i]] = true;
    }
    // Every pixel has one piece, inside that piece's box.
    int area[jigsaw::kMaxPieces] = {};
    for (int y = 0; y < h; ++y) {
      for (int x = 0; x < w; ++x) {
        const int p = jigsaw::owner(game, x, y);
        map[y * w + x] = static_cast<int16_t>(p);
        CHECK(p >= 0 && p < n);
        if (p < 0 || p >= n) continue;
        ++area[p];
        const jigsaw::Box b = jigsaw::pieceBox(game, p);
        CHECK(x >= b.x0 && x < b.x1 && y >= b.y0 && y < b.y1);
      }
    }
    CHECK(jigsaw::owner(game, -1, 0) == -1 && jigsaw::owner(game, w, 0) == -1);
    // The precomputed cuts the device draws with agree with owner() and
    // onCut() on every pixel and just off the picture.
    static jigsaw::Cuts cuts;
    jigsaw::makeCuts(cuts, game);
    CHECK(jigsaw::cutsMatch(cuts, game));
    bool cutsAgree = true;
    for (int y = -2; y < h + 2 && cutsAgree; ++y) {
      for (int x = -2; x < w + 2; ++x) {
        const int p = jigsaw::owner(game, x, y);
        if (jigsaw::ownerAt(game, cuts, x, y) != p) {
          cutsAgree = false;
          break;
        }
        if (p < 0) continue;
        for (int width = 1; width <= 3; ++width) {
          if (jigsaw::onCutAt(game, cuts, p, x, y, width) != jigsaw::onCut(game, p, x, y, width)) cutsAgree = false;
        }
      }
    }
    CHECK(cutsAgree);
    // Each piece is about a cell big and all in one part.
    const int cell = (w / game.cols) * (h / game.rows);
    for (int p = 0; p < n; ++p) {
      CHECK(area[p] * 100 > cell * 55 && area[p] * 100 < cell * 150);
      const int c = p % game.cols;
      const int r = p / game.cols;
      const int sx = (jigsaw::edgeX(game, c) + jigsaw::edgeX(game, c + 1)) / 2;
      const int sy = (jigsaw::edgeY(game, r) + jigsaw::edgeY(game, r + 1)) / 2;
      CHECK(map[sy * w + sx] == p);
      int top = 0;
      int reached = 0;
      stack[top++] = sy * w + sx;
      map[sy * w + sx] = -2;
      while (top > 0) {
        const int at = stack[--top];
        ++reached;
        const int x = at % w;
        const int y = at / w;
        const int next[4] = {x > 0 ? at - 1 : -1, x + 1 < w ? at + 1 : -1, y > 0 ? at - w : -1,
                             y + 1 < h ? at + w : -1};
        for (const int q : next) {
          if (q >= 0 && map[q] == p) {
            map[q] = -2;
            stack[top++] = q;
          }
        }
      }
      CHECK(reached == area[p]);
    }
    // Every inside edge has its tab, poking the way its sign says.
    const int off = jigsaw::knobRadius(game) * 4 / 5;
    for (int r = 0; r < game.rows; ++r) {
      for (int c = 0; c + 1 < game.cols; ++c) {
        const int s = game.across[r * jigsaw::kMaxSide + c];
        const int y = (jigsaw::edgeY(game, r) + jigsaw::edgeY(game, r + 1)) / 2;
        const int x = jigsaw::edgeX(game, c + 1) + (s > 0 ? off : -off - 1);
        CHECK(jigsaw::owner(game, x, y) == r * game.cols + (s > 0 ? c : c + 1));
      }
    }
    for (int r = 0; r + 1 < game.rows; ++r) {
      for (int c = 0; c < game.cols; ++c) {
        const int s = game.down[r * jigsaw::kMaxSide + c];
        const int x = (jigsaw::edgeX(game, c) + jigsaw::edgeX(game, c + 1)) / 2;
        const int y = jigsaw::edgeY(game, r + 1) + (s > 0 ? off : -off - 1);
        CHECK(jigsaw::owner(game, x, y) == (s > 0 ? r : r + 1) * game.cols + c);
      }
    }
  }
}

void testJigsawPlay() {
  kids::Rng rng;
  rng.seed(5);
  for (int g = 0; g < 9; ++g) {
    const kids::Level level = g % 3 == 0 ? kids::Level::Easy : g % 3 == 1 ? kids::Level::Normal : kids::Level::Hard;
    const int slots = jigsaw::traySlots(level);
    jigsaw::Game game;
    jigsaw::start(game, level, rng, 285, 381);
    const int n = jigsaw::pieceCount(game);
    CHECK(jigsaw::morePieces(game, slots) == (n > slots));
    // Nothing picked up: a tap on the board does nothing.
    CHECK(jigsaw::drop(game, 10, 10) == jigsaw::Drop::Nothing);
    // MORE PIECES goes round and back to the start.
    if (jigsaw::morePieces(game, slots)) {
      int turns = 0;
      do {
        jigsaw::nextPieces(game, slots);
        ++turns;
      } while (game.trayStart != 0 && turns < 10);
      CHECK(turns == (n + slots - 1) / slots);
    }
    // Pick up, put down.
    CHECK(jigsaw::select(game, slots, 0));
    CHECK(game.selected == game.tray[0]);
    CHECK(jigsaw::select(game, slots, 0));
    CHECK(game.selected == -1);
    CHECK(!jigsaw::select(game, slots, slots));
    int placed = 0;
    while (!jigsaw::solved(game) && placed < 100) {
      const int slot = rng.below(slots);
      const int piece = jigsaw::trayPiece(game, slots, slot);
      if (piece < 0) {
        jigsaw::nextPieces(game, slots);
        continue;
      }
      CHECK(jigsaw::select(game, slots, slot));
      // Somewhere else first: no good, and counted.
      const int other = (piece + 1) % n;
      if (!game.placed[other]) {
        const int ox = (jigsaw::edgeX(game, other % game.cols) + jigsaw::edgeX(game, other % game.cols + 1)) / 2;
        const int oy = (jigsaw::edgeY(game, other / game.cols) + jigsaw::edgeY(game, other / game.cols + 1)) / 2;
        const int before = game.wrong;
        CHECK(jigsaw::drop(game, ox, oy) == jigsaw::Drop::Wrong);
        CHECK(game.wrong == before + 1 && game.selected == piece);
      }
      const int x = (jigsaw::edgeX(game, piece % game.cols) + jigsaw::edgeX(game, piece % game.cols + 1)) / 2;
      const int y = (jigsaw::edgeY(game, piece / game.cols) + jigsaw::edgeY(game, piece / game.cols + 1)) / 2;
      const int left = game.trayCount;
      CHECK(jigsaw::drop(game, x, y) == jigsaw::Drop::Placed);
      CHECK(game.trayCount == left - 1 && game.placed[piece] && game.selected == -1);
      for (int i = 0; i < game.trayCount; ++i) CHECK(game.tray[i] != piece);
      // A placed piece's place takes nothing more.
      if (!jigsaw::solved(game)) {
        jigsaw::select(game, slots, 0);
        CHECK(jigsaw::drop(game, x, y) == jigsaw::Drop::Nothing);
        game.selected = -1;
      }
      ++placed;
    }
    CHECK(jigsaw::solved(game) && placed == n);
  }
}

// --- Night Lights -----------------------------------------------------------------

void testLights() {
  kids::Rng rng;
  rng.seed(31);
  const kids::Level levels[3] = {kids::Level::Easy, kids::Level::Normal, kids::Level::Hard};
  for (int g = 0; g < 300; ++g) {
    lights::Game game;
    lights::start(game, levels[g % 3], rng);
    CHECK(!lights::solved(game));
    CHECK(lights::lit(game) > 0);
    // Made by tapping distinct windows from dark, so tapping the same ones
    // again solves it: a toggle is its own undo.
    CHECK(game.made > 0 && game.made <= game.side * game.side);
  }
  lights::Game game;
  game.side = 3;
  lights::toggle(game, 1, 1);
  CHECK(lights::lit(game) == 5);
  lights::toggle(game, 0, 0);
  CHECK(lights::lit(game) == 4);
  CHECK(lights::tap(game, 0, 0));
  CHECK(lights::tap(game, 1, 1));
  CHECK(lights::solved(game));
  CHECK(!lights::tap(game, 0, 0));
}

// --- screens --------------------------------------------------------------------

// The X4 Pro: a landscape-native 800x480 panel read upright.
struct Canvas {
  uint8_t fb[800 * 480 / 8] = {};
  fui::DisplayTarget target{fb, 800, 480, 100};
  toybox::Interactions interactions;

  Canvas() { std::memset(fb, 0xFF, sizeof(fb)); }

  fui::DeviceContext device() const {
    fui::DeviceContext ctx = target.deviceContext();
    ctx.hasTouch = true;
    ctx.hasButtons = true;
    return ctx;
  }

  void save(const std::string& dir, const char* name) const {
    if (dir.empty()) return;
    const std::string path = dir + "/" + name + ".pgm";
    FILE* out = std::fopen(path.c_str(), "wb");
    if (out == nullptr) return;
    std::fprintf(out, "P5 800 480 255\n");
    for (int i = 0; i < 800 * 480; ++i) {
      const bool ink = ((fb[i >> 3] >> (7 - (i & 7))) & 1) == 0;
      std::fputc(ink ? 0 : 255, out);
    }
    std::fclose(out);
  }
};

template <typename Build>
void draw(const std::string& dir, const char* name, Build build) {
  Canvas canvas;
  const fui::DeviceContext ctx = canvas.device();
  const fui::InputSnapshot noInput{};
  toybox::Frame frame(canvas.target, ctx, noInput, canvas.interactions);
  toybox::Screen screen(frame, toybox::themeTokens());
  build(screen);
  CHECK(!canvas.interactions.overflowed());
  canvas.save(dir, name);
}

void testScreens(const std::string& dir) {
  static const char* const pages[] = {"ONE PAGE OF HOW TO PLAY.", "AND ANOTHER."};
  draw(dir, "menu", [](toybox::Screen& screen) {
    kidsui::MenuModel model;
    model.title = "MEMORY";
    model.playSubtitle = "AGAINST THE DEVICE";
    model.pass = true;
    model.nearby = true;
    model.record = "YOU 2    DEVICE 1";
    model.picture = 13;
    kidsui::buildMenu(screen, model);
  });
  draw(dir, "howto", [](toybox::Screen& screen) {
    kidsui::HowToModel model;
    model.pages = pages;
    model.count = 2;
    kidsui::buildHowTo(screen, "HOW TO PLAY", model);
  });
  draw(dir, "pass", [](toybox::Screen& screen) {
    kidsui::PassModel model;
    model.title = "GO FISH";
    model.who = "PLAYER 2";
    kidsui::buildPass(screen, model);
  });
  draw(dir, "cards", [](toybox::Screen& screen) {
    kidsui::playChrome(screen, "CARDS");
    kidsui::statusPill(screen, "YOUR TURN");
    const fui::Rect body = screen.body();
    int i = 0;
    for (int row = 0; row < 5; ++row) {
      for (int col = 0; col < 5; ++col, ++i) {
        const fui::Rect card =
            fui::makeRect(static_cast<int16_t>(body.x + col * 90), static_cast<int16_t>(body.y + row * 116), 84, 110);
        if (i == 3) {
          kidsui::cardBack(screen, card, kidsart::Back::Fish);
        } else if (i == 4) {
          kidsui::cardBack(screen, card, kidsart::Back::Maid);
        } else if (i == 5) {
          kidsui::cardFace(screen, card, kidsui::kOldMaidCard);
        } else {
          kidsui::cardFace(screen, card, i % kidsart::cardCount());
        }
      }
    }
  });
}

}  // namespace

int main(int argc, char** argv) {
  const std::string dir = argc > 1 ? argv[1] : "";
  testArt();
  testMemoryDeal();
  testMemoryTurns();
  testMemoryLevels();
  testGoFish();
  testOldMaid();
  testWar();
  testSnakes();
  testDots();
  testNim();
  testMazes();
  testDotToDot();
  testColouring();
  testJigsawPicture();
  testJigsawCut();
  testJigsawPlay();
  testLights();
  testScreens(dir);
  std::printf("%d checks, %d failed\n", checks, failures);
  return failures == 0 ? 0 : 1;
}
