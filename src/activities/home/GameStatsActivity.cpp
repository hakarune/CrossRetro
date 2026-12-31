#include "GameStatsActivity.h"

#include <GfxRenderer.h>
#include <I18n.h>

#include "HapticFeedback.h"
#include "components/UITheme.h"
#include "games/GameLauncher.h"
#include "games/PlayHistory.h"

using gameviews::PAGE_COUNT;

void GameStatsActivity::onEnter() {
  Activity::onEnter();
  stats = playhistory::load();
  today = playhistory::today();
  const Rect safe = UITheme::getInstance().getScreenSafeArea(renderer, true, false);
  const Rect header = UITheme::getInstance().getHeaderRect(renderer, true, false);
  const int top = header.y + header.height + UITheme::getContentArea(renderer).y;
  area = readingviews::Box{safe.x, top, safe.width, safe.y + safe.height - top};
  requestUpdate();
}

void GameStatsActivity::turn(const int by) {
  page = (page + by + PAGE_COUNT) % PAGE_COUNT;
  requestUpdate();
}

void GameStatsActivity::loop() {
  if (mappedInput.wasReleased(MappedInputManager::Button::Back)) {
    finish();
    return;
  }
  const auto swipe = mappedInput.wasSwipe();
  if (swipe == MappedInputManager::SwipeDir::Left || swipe == MappedInputManager::SwipeDir::Up) {
    turn(1);
    return;
  }
  if (swipe == MappedInputManager::SwipeDir::Right || swipe == MappedInputManager::SwipeDir::Down) {
    turn(-1);
    return;
  }
  int x = 0;
  int y = 0;
  if (mappedInput.wasScreenTapped(x, y) && area.contains(x, y)) {
    haptic_feedback::touchAction();
    turn(x < area.x + area.w / 2 ? -1 : 1);
    return;
  }
  buttonNavigator.onNext([this] { turn(1); });
  buttonNavigator.onPrevious([this] { turn(-1); });
}

void GameStatsActivity::render(RenderLock&&) {
  renderer.clearScreen();
  GUI.drawHeader(renderer, UITheme::getInstance().getHeaderRect(renderer, true, false),
                 page == 0 ? tr(STR_GAMES_STATS) : tr(STR_WIDGET_GAME_MEDALS));
  gameviews::drawPage(renderer, area, stats, today, gamelauncher::hasMachines(), page);
  const auto labels = mappedInput.mapLabels(tr(STR_BACK), "", tr(STR_DIR_UP), tr(STR_DIR_DOWN));
  GUI.drawButtonHints(renderer, labels.btn1, labels.btn2, labels.btn3, labels.btn4);
  renderer.displayBuffer();
}
