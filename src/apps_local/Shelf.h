#pragma once

class GfxRenderer;
class MappedInputManager;

// CrossRetro's own part of the Games shelf: the emulators, which are built into the firmware.
// The shelf itself, and every other game, is CrossDeck's (src/activities/store/).
namespace shelf {

// How a built-in game closes: back to the shelf that opened it.
void leave(GfxRenderer& renderer, MappedInputManager& mappedInput);

}  // namespace shelf
