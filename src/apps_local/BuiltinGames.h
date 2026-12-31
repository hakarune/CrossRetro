#pragma once

#include <cstdint>
#include <memory>

#include "games/PlayStats.h"

class Activity;
class GfxRenderer;
class MappedInputManager;

// The emulators. They need the processor to themselves, so they are part of the firmware and not
// apps from the store. They come first on the Games shelf.
namespace builtingames {

struct Game {
  const char* title;
  const char* description;
  playstats::Kind kind;
  // 96 x 96 in the store's icon format: rows from the top, 1 is ink.
  const uint8_t* picture;
  std::unique_ptr<Activity> (*create)(GfxRenderer&, MappedInputManager&);
};

// Those this reader can run. `hasTouch`: their screens are worked by touch, but for the Z-machine's.
int count(bool hasTouch);
const Game& at(int index);

}  // namespace builtingames
