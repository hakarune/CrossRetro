#include "BuiltinGames.h"

#include "Shelf.h"
#include "activities/Activity.h"
#include "activities/ActivityManager.h"
#include "art/BuiltinArt.h"
#include "zmachine/ZMachineActivity.h"

// The Game Boy and the Apple II hold a whole cartridge or disk in memory, which takes PSRAM.
#if defined(BOARD_HAS_PSRAM)
#include "apple2/Apple2Activity.h"
#include "gameboy/GameBoyActivity.h"
#endif

namespace {

// The ones without touch first: count() leaves the rest out.
constexpr builtingames::Game GAMES[] = {
    {"Text Adventure", "Z-machine stories from the card", playstats::Kind::Story, picture_zmachine_96,
     &ZMachineActivity::create},
#if defined(BOARD_HAS_PSRAM)
    {"GB Emulator", "Game Boy and Game Boy Color", playstats::Kind::GameBoy, picture_gameboy_96,
     &GameBoyActivity::create},
    {"A2 Emulator", "Apple II disks from the card", playstats::Kind::Apple2, picture_apple2_96,
     &Apple2Activity::create},
#endif
};
constexpr int WITHOUT_TOUCH = 1;

}  // namespace

int builtingames::count(const bool hasTouch) {
  return hasTouch ? static_cast<int>(sizeof(GAMES) / sizeof(GAMES[0])) : WITHOUT_TOUCH;
}

const builtingames::Game& builtingames::at(const int index) { return GAMES[index]; }

void shelf::leave(GfxRenderer&, MappedInputManager&) { Activity::finish(); }
