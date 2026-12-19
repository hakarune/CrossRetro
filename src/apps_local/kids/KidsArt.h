#pragma once

// The kids games' pictures. Freestanding: the arrays live in
// KidsArt.generated.h (tools_local/kids/gen_kids_art.py) and only KidsArt.cpp
// includes them, so the 50KB of art is in the image once however many games use
// it.
//
// Every bitmap here is BW1: rows top to bottom, MSB first, a set bit is ink.
// That is FreeInkUI's BitmapFormat::BW1, so a picture is drawn with
// target().bitmap(rect, kidsart::cardBitmap(i), BitmapMode::Contain), which
// scales it to whatever card size a level deals.

#include <cstddef>
#include <cstdint>

namespace kidsart {

// The card pictures: 40 animals and things, 80 pixels square.
constexpr int kCardSide = 80;
int cardCount();
const char* cardLabel(int index);
const uint8_t* cardBits(int index);

// The Old Maid card's face.
const uint8_t* oldMaidBits();

// Card backs, 64 by 92: the fish scales, the circuit board and the Old Maid
// pattern from Card Corner.
enum class Back : uint8_t { Fish = 0, Circuit, Maid };
constexpr int kBackWidth = 64;
constexpr int kBackHeight = 92;
const uint8_t* backBits(Back back);

// The big pictures, 200 pixels square, outline style: Colouring, Dot to Dot and
// the sliding puzzle use these. Stored run-length coded; decode one into a
// caller's buffer of kBigBytes.
constexpr int kBigSide = 200;
constexpr int kBigBytes = kBigSide * kBigSide / 8;
int bigCount();
const char* bigLabel(int index);
// False if the stored runs do not add up to exactly one picture.
bool decodeBig(int index, uint8_t* out);
// kDots points round the outside of the picture, clockwise from the top, as
// x,y byte pairs in picture pixels.
constexpr int kDots = 40;
const uint8_t* bigDots(int index);

// Whether pixel (x, y) of a decoded big picture is ink.
inline bool inkAt(const uint8_t* bits, const int x, const int y) {
  if (x < 0 || y < 0 || x >= kBigSide || y >= kBigSide) return true;
  return (bits[y * (kBigSide / 8) + (x >> 3)] >> (7 - (x & 7))) & 1;
}

}  // namespace kidsart
