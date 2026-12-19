#include "KidsArt.h"

#include <cstring>

#include "KidsArt.generated.h"

namespace kidsart {

static_assert(data::kCardSide == kCardSide, "regenerate KidsArt.generated.h or fix kCardSide");
static_assert(data::kBigSide == kBigSide, "regenerate KidsArt.generated.h or fix kBigSide");
static_assert(data::kBackWidth == kBackWidth && data::kBackHeight == kBackHeight, "card back size changed");
static_assert(data::kDots == kDots, "dot count changed");

namespace {
constexpr int kCards = static_cast<int>(sizeof(data::kCards) / sizeof(data::kCards[0]));
constexpr int kBigs = static_cast<int>(sizeof(data::kBigs) / sizeof(data::kBigs[0]));
}  // namespace

int cardCount() { return kCards; }

const char* cardLabel(const int index) {
  if (index < 0 || index >= kCards) return "";
  return data::kCards[index].label;
}

const uint8_t* cardBits(const int index) {
  if (index < 0 || index >= kCards) return nullptr;
  return data::kCards[index].bits;
}

const uint8_t* oldMaidBits() { return data::kOldMaid.bits; }

const uint8_t* backBits(const Back back) { return data::kBacks[static_cast<int>(back)]; }

int bigCount() { return kBigs; }

const char* bigLabel(const int index) {
  if (index < 0 || index >= kBigs) return "";
  return data::kBigs[index].label;
}

const uint8_t* bigDots(const int index) {
  if (index < 0 || index >= kBigs) return nullptr;
  return data::kBigs[index].dots;
}

bool decodeBig(const int index, uint8_t* out) {
  if (index < 0 || index >= kBigs || out == nullptr) return false;
  std::memset(out, 0, kBigBytes);
  const uint8_t* runs = data::kBigs[index].rle;
  const size_t length = data::kBigs[index].rleBytes;
  constexpr int kPixels = kBigSide * kBigSide;
  int at = 0;
  bool ink = false;
  for (size_t i = 0; i < length;) {
    int run = runs[i++];
    if (run & 0x80) {
      if (i >= length) return false;
      run = ((run & 0x7F) << 7) | runs[i++];
    }
    if (at + run > kPixels) return false;
    if (ink) {
      for (int p = at; p < at + run; ++p) out[p >> 3] |= static_cast<uint8_t>(0x80 >> (p & 7));
    }
    at += run;
    ink = !ink;
  }
  return at == kPixels;
}

}  // namespace kidsart
