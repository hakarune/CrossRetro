#pragma once

#include <string>

#include "PlayStats.h"

// Keeps PlayStats in /.crosspoint/play_history.bin. Nothing of it leaves the reader. Main loop only.
namespace playhistory {

playstats::PlayStats load();
// Today, as the stats count days; NO_DAY while the clock is not set.
int32_t today();

// A game starts. It is written down at once, so that it can be gone on with whatever happens to the reader.
void begin(playstats::Kind kind, const std::string& path, const std::string& title);
// The game that began is over. Does nothing when there is none, so whoever may end one can call it.
void end();

}  // namespace playhistory
