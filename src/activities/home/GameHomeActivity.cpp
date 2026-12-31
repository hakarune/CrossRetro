#include "GameHomeActivity.h"

#include <GfxRenderer.h>
#include <HalDisplay.h>
#include <I18n.h>
#include <Logging.h>
#include <Memory.h>

#include <algorithm>

#include "GameStatsActivity.h"
#include "HapticFeedback.h"
#include "HomeMenu.h"
#include "components/UITheme.h"
#include "games/GameLauncher.h"

using gameviews::Spot;

namespace {
Spot topSpot(const size_t index) { return static_cast<Spot>(static_cast<size_t>(Spot::Top) + index); }
}  // namespace

void GameHomeActivity::onEnter() {
  // The card is read here, so the render task has to wait until all is in place.
  RenderLock lock(*this);
  Activity::onEnter();
  const Rect content = UITheme::getContentArea(renderer);
  const auto& metrics = UITheme::getInstance().getMetrics();
  const int top = metrics.homeTopPadding;
  const int bottom = std::min(content.y + content.height, renderer.getScreenHeight() - metrics.buttonHintsHeight);
  layout = gameviews::layoutHome(renderer, gameviews::Box{content.x, top, content.width, bottom - top});
  loadModel();
  if (menuItem != HomeMenuItem::NONE) selected = Spot::Menu;
  requestUpdate();
}

void GameHomeActivity::loadModel() {
  model = gamelauncher::load();
  selected = model.last.empty() ? Spot::AllGames : Spot::Resume;
}

std::vector<Spot> GameHomeActivity::spots() const {
  std::vector<Spot> all;
  if (!model.last.empty()) all.push_back(Spot::Resume);
  for (size_t i = 0; i < model.top.size(); ++i) all.push_back(topSpot(i));
  all.insert(all.end(), {Spot::Medals, Spot::AllGames, Spot::Menu});
  return all;
}

void GameHomeActivity::step(const int by) {
  const auto all = spots();
  const int count = static_cast<int>(all.size());
  const int at = static_cast<int>(std::find(all.begin(), all.end(), selected) - all.begin());
  selected = all[by > 0 ? ButtonNavigator::nextIndex(at, count) : ButtonNavigator::previousIndex(at, count)];
  requestUpdate();
}

void GameHomeActivity::openMenu() {
  menuEntries = homemenu::menuItems(homemenu::loadShelves(mappedInput.hasTouch()));
  std::vector<std::string> labels;
  labels.reserve(menuEntries.size());
  int current = 0;
  for (size_t i = 0; i < menuEntries.size(); ++i) {
    labels.emplace_back(homemenu::label(menuEntries[i]));
    if (menuEntries[i] == menuItem) current = static_cast<int>(i);
  }
  menu.show(StrId::STR_HOME_MENU, std::move(labels), current, [this](const int index) {
    menuItem = menuEntries[index];
    homemenu::open(menuItem);
  });
  requestUpdate();
}

void GameHomeActivity::openStats(const int page) {
  auto stats = makeUniqueNoThrow<GameStatsActivity>(renderer, mappedInput, page);
  if (!stats) {
    LOG_ERR("HOME", "OOM: play stats screen");
    return;
  }
  startActivityForResult(std::move(stats), [this](const ActivityResult&) { requestUpdate(); });
}

void GameHomeActivity::play(const playstats::Game& game) {
  gamelauncher::open(*this, game, renderer, mappedInput, [this] {
    RenderLock lock(*this);
    loadModel();
    requestUpdate();
  });
}

void GameHomeActivity::activate(const Spot spot) {
  selected = spot;
  switch (spot) {
    case Spot::Resume:
      if (!model.last.empty()) play(model.last.front().game);
      break;
    case Spot::Medals:
      openStats(1);
      break;
    case Spot::AllGames:
      homemenu::open(HomeMenuItem::SHELF_GAMES);
      break;
    case Spot::Menu:
      openMenu();
      break;
    default: {
      const size_t index = static_cast<size_t>(spot) - static_cast<size_t>(Spot::Top);
      if (index < model.top.size()) play(model.top[index].game);
      break;
    }
  }
}

void GameHomeActivity::loop() {
  if (menu.handleInput(mappedInput, [this] { requestUpdate(); })) return;

  int x = 0;
  int y = 0;
  if (mappedInput.wasScreenTapped(x, y)) {
    const auto tapped = [&](const gameviews::Box& box) {
      if (!box.contains(x, y)) return false;
      haptic_feedback::touchAction();
      return true;
    };
    if (tapped(layout.resume)) return activate(model.last.empty() ? Spot::AllGames : Spot::Resume);
    if (tapped(layout.totals)) return openStats(0);
    if (tapped(layout.medals)) return activate(Spot::Medals);
    if (tapped(layout.allGames)) return activate(Spot::AllGames);
    if (tapped(layout.menu)) return activate(Spot::Menu);
    std::vector<gameviews::Box> drawn;
    {
      RenderLock lock(*this);
      drawn = places;
    }
    for (size_t i = 0; i < drawn.size(); ++i) {
      if (tapped(drawn[i])) return activate(topSpot(i));
    }
  }

  buttonNavigator.onNext([this] { step(1); });
  buttonNavigator.onPrevious([this] { step(-1); });
  // Back goes on with the last game, as it opens the book on the other Home screens.
  if (mappedInput.wasReleased(MappedInputManager::Button::Back)) {
    activate(model.last.empty() ? Spot::AllGames : Spot::Resume);
    return;
  }
  if (mappedInput.wasReleased(MappedInputManager::Button::Confirm)) activate(selected);
}

void GameHomeActivity::render(RenderLock&&) {
  if (firstRenderDone && menu.processRender(renderer, mappedInput)) return;
  const auto& metrics = UITheme::getInstance().getMetrics();
  renderer.clearScreen();
  // Home is the bottom of the stack: no back button in its header.
  GUI.drawHeader(renderer,
                 Rect{0, metrics.topPadding, renderer.getScreenWidth(), metrics.homeTopPadding - metrics.topPadding},
                 nullptr, nullptr, false);
  places = gameviews::drawHome(renderer, layout, model, selected);
  const auto labels = mappedInput.mapLabels(model.last.empty() ? tr(STR_STORE_SHELF_GAMES) : tr(STR_RESUME),
                                            tr(STR_SELECT), tr(STR_DIR_UP), tr(STR_DIR_DOWN));
  GUI.drawButtonHints(renderer, labels.btn1, labels.btn2, labels.btn3, labels.btn4);
  renderer.displayBuffer(cleanInitialRefresh && !firstRenderDone ? HalDisplay::HALF_REFRESH
                                                                 : HalDisplay::FAST_REFRESH);
  firstRenderDone = true;
}
