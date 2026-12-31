#include "GameLauncher.h"

#include <HalStorage.h>
#include <Logging.h>
#include <Memory.h>

#include <memory>
#include <utility>

#include "PlayHistory.h"
#include "activities/Activity.h"
#if defined(CROSSDECK_RUNTIME) && CROSSDECK_RUNTIME
#include "activities/deck/DeckAppActivity.h"
#endif
#include "apps_local/BuiltinGames.h"
#include "store/AppIcons.h"

using playstats::Kind;

namespace {
std::string asked;

struct Picture {
  uint8_t bytes[appstore::ICON_BYTES];
};

const builtingames::Game* builtin(const Kind kind) {
#if defined(BOARD_HAS_PSRAM)
  constexpr bool HAS_ALL = true;
#else
  constexpr bool HAS_ALL = false;
#endif
  for (int i = 0; i < builtingames::count(HAS_ALL); ++i) {
    if (builtingames::at(i).kind == kind) return &builtingames::at(i);
  }
  return nullptr;
}
}  // namespace

bool gamelauncher::available(const playstats::Game& game) {
  if (game.kind == Kind::App) {
#if defined(CROSSDECK_RUNTIME) && CROSSDECK_RUNTIME
    return Storage.exists((game.path + "/app.bin").c_str());
#else
    return false;
#endif
  }
  return builtin(game.kind) != nullptr && Storage.exists(game.path.c_str());
}

bool gamelauncher::hasMachines() { return builtin(Kind::GameBoy) != nullptr; }

bool gamelauncher::open(Activity& from, const playstats::Game& game, GfxRenderer& renderer,
                        MappedInputManager& mappedInput, std::function<void()> done) {
  std::unique_ptr<Activity> activity;
  if (const auto* emulator = builtin(game.kind)) {
    activity = emulator->create(renderer, mappedInput);
    // It counts the time itself, once the game has started.
    if (activity) asked = game.path;
#if defined(CROSSDECK_RUNTIME) && CROSSDECK_RUNTIME
  } else if (game.kind == Kind::App) {
    activity = makeUniqueNoThrow<DeckAppActivity>(renderer, mappedInput, game.path, game.title);
    if (activity) playhistory::begin(Kind::App, game.path, game.title);
#endif
  }
  if (!activity) {
    LOG_ERR("PLAY", "Could not open %s", game.path.c_str());
    return false;
  }
  from.startActivityForResult(std::move(activity), [done = std::move(done)](const ActivityResult&) {
    playhistory::end();
    done();
  });
  return true;
}

std::string gamelauncher::takeAsked() { return std::exchange(asked, std::string()); }

gameviews::Model gamelauncher::load() {
  gameviews::Model model;
  const auto stats = playhistory::load();
  const int32_t today = playhistory::today();
  model.totalSeconds = stats.totalSeconds();
  model.gamesPlayed = stats.gamesPlayed();
  model.clockKnown = today != playstats::NO_DAY;
  model.streak = stats.streak(today);
  model.medals = stats.earnedCount();
  model.newestMedal = stats.newestMedal();
  model.nextMedal = stats.nextMedal(today, hasMachines());
  if (model.nextMedal >= 0) model.nextProgress = stats.medalProgress(model.nextMedal, today);
  model.medalsToEarn = 0;
  for (int i = 0; i < playstats::MEDAL_COUNT; ++i) {
    model.medalsToEarn += stats.earned(i) || playstats::PlayStats::possible(i, hasMachines());
  }

  appstore::AppIcons icons;
  bool iconsOpen = false;
  const auto tileOf = [&](const playstats::Game& game) {
    gameviews::Tile tile;
    tile.game = game;
    if (const auto* emulator = builtin(game.kind)) {
      tile.machine = emulator->title;
      tile.builtin = emulator->picture;
      return tile;
    }
    // The folder has the app's id for its name.
    const std::string id = game.path.substr(game.path.find_last_of('/') + 1);
    const auto bits = makeUniqueNoThrow<Picture>();
    if (!bits) return tile;
    bool found = icons.load(id, game.path, bits->bytes);
    if (!found && !iconsOpen) {
      icons.open();
      iconsOpen = true;
      found = icons.load(id, game.path, bits->bytes);
    }
    if (found) tile.own.assign(bits->bytes, bits->bytes + sizeof(bits->bytes));
    return tile;
  };
  for (const auto& game : stats.games()) {
    if (!available(game)) continue;
    model.last.push_back(tileOf(game));
    break;
  }
  for (const int place : stats.mostPlayed()) {
    if (model.top.size() == gameviews::MOST_TOP) break;
    if (available(stats.games()[place])) model.top.push_back(tileOf(stats.games()[place]));
  }
  return model;
}
