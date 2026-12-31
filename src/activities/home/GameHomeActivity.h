#pragma once

#include <vector>

#include "activities/Activity.h"
#include "components/GameViews.h"
#include "components/OptionPopup.h"
#include "util/ButtonNavigator.h"

// The gaming home screen: the last game to go on with, the five most played, the medals, and the ways to
// all games and everywhere else. Settings > Display > Home Screen picks it.
class GameHomeActivity final : public Activity {
  ButtonNavigator buttonNavigator;
  OptionPopup menu;
  std::vector<HomeMenuItem> menuEntries;
  gameviews::Model model;
  gameviews::HomeLayout layout;
  std::vector<gameviews::Box> places;  // of the shelf's games, once drawn
  gameviews::Spot selected = gameviews::Spot::AllGames;
  HomeMenuItem menuItem;  // where the menu opens: the place just left
  const bool cleanInitialRefresh;
  bool firstRenderDone = false;

  void loadModel();
  std::vector<gameviews::Spot> spots() const;
  void step(int by);
  void openMenu();
  void openStats(int page);
  void play(const playstats::Game& game);
  void activate(gameviews::Spot spot);

 public:
  explicit GameHomeActivity(GfxRenderer& renderer, MappedInputManager& mappedInput,
                            HomeMenuItem initialMenuItem = HomeMenuItem::NONE, bool cleanInitialRefresh = false)
      : Activity("Home", renderer, mappedInput), menuItem(initialMenuItem), cleanInitialRefresh(cleanInitialRefresh) {}
  void onEnter() override;
  void loop() override;
  void render(RenderLock&&) override;
  bool isHomeActivity() const override { return true; }
};
