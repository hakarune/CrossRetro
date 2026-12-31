#pragma once

#include <cstdint>
#include <functional>
#include <string>

#include "PlayStats.h"
#include "components/GameViews.h"

class Activity;
class GfxRenderer;
class MappedInputManager;

// Opens a game of the play history again.
namespace gamelauncher {

// What the gaming home and the widgets show: the games that are still on the card.
gameviews::Model load();
// This reader has the Game Boy and the Apple II.
bool hasMachines();
// Plays it on top of `from`; `done` once it is over. False when there was no memory.
bool open(Activity& from, const playstats::Game& game, GfxRenderer& renderer, MappedInputManager& mappedInput,
          std::function<void()> done);

// The game is still on the card, and this reader can play it.
bool available(const playstats::Game& game);
// The game open() was called for: an emulator asks on its way in and opens it. "" when it was opened by itself.
std::string takeAsked();

}  // namespace gamelauncher
