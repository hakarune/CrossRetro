#pragma once

#include "activities/Activity.h"
#include "components/GameViews.h"
#include "util/ButtonNavigator.h"

// How much was played, and the medals for it.
class GameStatsActivity final : public Activity {
  ButtonNavigator buttonNavigator;
  playstats::PlayStats stats;
  int32_t today = playstats::NO_DAY;
  readingviews::Box area;
  int page;

  void turn(int by);

 public:
  explicit GameStatsActivity(GfxRenderer& renderer, MappedInputManager& mappedInput, int page = 0)
      : Activity("GameStats", renderer, mappedInput), page(page) {}
  void onEnter() override;
  void loop() override;
  void render(RenderLock&&) override;
};
