#pragma once

// The sliding picture puzzle: a picture cut into squares, one taken away and
// the rest jumbled. Tap a square next to the gap (or in line with it, to slide
// a whole row) and it slides in. Put the picture back together. Freestanding.
//
// The level is the cut: 3 by 3, 4 by 4 or 5 by 5. The jumble is made by
// sliding from the solved picture, so every puzzle can be solved.

#include <cstdint>

#include "../KidsCommon.h"

namespace sliding {

constexpr int kMaxSide = 5;
constexpr uint8_t kGap = 0xFF;

struct Game {
  uint8_t side = 0;
  uint8_t picture = 0;
  // tile[i] is which piece sits at place i; kGap is the empty place.
  uint8_t tile[kMaxSide * kMaxSide] = {};
  uint16_t moves = 0;
};

constexpr int sideFor(const kids::Level level) {
  return level == kids::Level::Easy ? 3 : level == kids::Level::Normal ? 4 : 5;
}

inline int gapAt(const Game& game) {
  for (int i = 0; i < game.side * game.side; ++i) {
    if (game.tile[i] == kGap) return i;
  }
  return 0;
}

inline bool solved(const Game& game) {
  if (game.side == 0) return false;
  const int n = game.side * game.side;
  for (int i = 0; i < n - 1; ++i) {
    if (game.tile[i] != i) return false;
  }
  return game.tile[n - 1] == kGap;
}

// Slide toward the gap from place `at`, which must share its row or column.
inline bool slide(Game& game, const int at) {
  const int n = game.side * game.side;
  if (at < 0 || at >= n) return false;
  const int gap = gapAt(game);
  if (at == gap) return false;
  const int ax = at % game.side;
  const int ay = at / game.side;
  const int gx = gap % game.side;
  const int gy = gap / game.side;
  if (ax != gx && ay != gy) return false;
  const int step = ax == gx ? (ay > gy ? game.side : -game.side) : (ax > gx ? 1 : -1);
  int hole = gap;
  while (hole != at) {
    game.tile[hole] = game.tile[hole + step];
    hole += step;
  }
  game.tile[at] = kGap;
  return true;
}

inline void start(Game& game, const kids::Level level, kids::Rng& rng, const int picture) {
  game = Game{};
  game.side = static_cast<uint8_t>(sideFor(level));
  game.picture = static_cast<uint8_t>(picture);
  const int n = game.side * game.side;
  for (int i = 0; i < n - 1; ++i) game.tile[i] = static_cast<uint8_t>(i);
  game.tile[n - 1] = kGap;
  // Random single slides, never straight back, enough to scatter every piece.
  int last = -1;
  const int shuffles = n * 12;
  for (int s = 0; s < shuffles || solved(game); ++s) {
    const int gap = gapAt(game);
    const int gx = gap % game.side;
    const int gy = gap / game.side;
    int options[4];
    int count = 0;
    if (gx > 0 && gap - 1 != last) options[count++] = gap - 1;
    if (gx + 1 < game.side && gap + 1 != last) options[count++] = gap + 1;
    if (gy > 0 && gap - game.side != last) options[count++] = gap - game.side;
    if (gy + 1 < game.side && gap + game.side != last) options[count++] = gap + game.side;
    const int at = options[rng.below(count)];
    slide(game, at);
    last = gap;
  }
}

inline bool move(Game& game, const int at) {
  if (solved(game) || !slide(game, at)) return false;
  ++game.moves;
  return true;
}

}  // namespace sliding
