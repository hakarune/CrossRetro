#include <GfxRenderer.h>
#include <I18n.h>
#include <gtest/gtest.h>

#include <cstdlib>
#include <string>

#include "src/apps_local/art/BuiltinArt.h"
#include "src/components/GameViews.h"

using namespace gameviews;
using namespace playstats;

namespace {
constexpr int64_t EVENING = 1790812800 + 72000;  // 2026-10-01 20:00 UTC

struct Screen {
  const char* name;
  int width, height;
};
constexpr Screen SCREENS[] = {{"x4", 480, 800}, {"x3", 528, 792}, {"small", 480, 640}, {"large", 758, 1024}};

void save(const GfxRenderer& gfx, const std::string& name) {
  if (const char* folder = std::getenv("READING_VIEWS_OUT")) gfx.savePbm((std::string(folder) + "/" + name + ".pbm").c_str());
}

// Text stays on the screen and off other text.
void expectClean(const GfxRenderer& gfx, const std::string& name) {
  EXPECT_EQ(gfx.outside, 0) << name;
  for (size_t i = 0; i < gfx.texts.size(); ++i) {
    const auto& a = gfx.texts[i];
    EXPECT_TRUE(a.x >= 0 && a.y >= 0 && a.x + a.w <= gfx.width && a.y + a.h <= gfx.height) << name << ": " << a.text;
    for (size_t j = i + 1; j < gfx.texts.size(); ++j) {
      const auto& b = gfx.texts[j];
      const bool apart = a.x + a.w <= b.x || b.x + b.w <= a.x || a.y + a.h <= b.y || b.y + b.h <= a.y;
      EXPECT_TRUE(apart) << name << ": \"" << a.text << "\" and \"" << b.text << "\"";
    }
  }
}

Model full() {
  Model m;
  constexpr const char* TITLES[] = {"Tobu Tobu Girl", "The Hitchhiker's Handbook to a Very Long Title", "Checkers",
                                    "Oregon", "Supercalifragilisticexpialidocious"};
  const uint8_t* const pictures[] = {picture_gameboy_96, picture_zmachine_96, nullptr, picture_apple2_96, picture_gameboy_96};
  for (int i = 0; i < 5; ++i) {
    Tile tile;
    tile.game.title = TITLES[i];
    tile.game.seconds = 40000 - i * 9000;
    tile.builtin = pictures[i];
    if (i != 2) tile.machine = "GB Emulator";
    m.top.push_back(tile);
    if (i == 1) m.last.push_back(tile);
  }
  m.totalSeconds = 110000;
  m.gamesPlayed = 12;
  m.clockKnown = true;
  m.streak = 4;
  m.medals = 9;
  m.newestMedal = 14;
  m.nextMedal = 5;
  m.nextProgress = 4;
  return m;
}
}  // namespace

TEST(GameViews, TheHomeFitsEveryScreen) {
  I18N.setLanguage(Language::EN);
  for (const Screen& screen : SCREENS) {
    const Box area{0, 56, screen.width, screen.height - 96};
    Model empty;
    empty.nextMedal = 0;
    for (const bool played : {true, false}) {
      const Model model = played ? full() : empty;
      for (int spot = 0; spot < static_cast<int>(Spot::Count); ++spot) {
        GfxRenderer gfx(screen.width, screen.height);
        const auto layout = gameviews::layoutHome(gfx, area);
        EXPECT_LE(layout.menu.bottom(), area.bottom()) << screen.name;
        const auto places = gameviews::drawHome(gfx, layout, model, static_cast<Spot>(spot));
        EXPECT_EQ(places.size(), model.top.size());
        for (const Box& place : places) {
          EXPECT_GE(place.x, 0);
          EXPECT_LE(place.right(), screen.width);
          EXPECT_LE(place.bottom(), layout.medals.y) << screen.name;
        }
        const std::string name = std::string("games-") + screen.name + (played ? "-" : "-empty-") + std::to_string(spot);
        expectClean(gfx, name);
        save(gfx, name);
      }
    }
  }
}

TEST(GameViews, ThePagesFitEveryScreen) {
  I18N.setLanguage(Language::EN);
  PlayStats stats, empty;
  for (int i = 0; i < 14; ++i) {
    const std::string title = i % 3 ? "Game " + std::to_string(i) : "A Game With Quite a Long Title Indeed, Volume " + std::to_string(i);
    stats.open(i % 2 ? Kind::GameBoy : Kind::Story, "/" + std::to_string(i), title, NO_DAY);
    stats.played(500 * (i + 1), EVENING + i * 86400, 0);
  }
  const int32_t today = readingstats::dayOf(EVENING, 0) + 13;
  for (const Screen& screen : SCREENS) {
    for (const bool machines : {true, false}) {
      for (int page = 0; page < PAGE_COUNT; ++page) {
        for (const auto* shown : {&stats, &empty}) {
          GfxRenderer gfx(screen.width, screen.height);
          gameviews::drawPage(gfx, Box{0, 70, screen.width, screen.height - 110}, *shown, shown == &stats ? today : NO_DAY, machines, page);
          const std::string name = std::string("playstats-") + screen.name + "-" + std::to_string(page) +
                                   (machines ? "" : "-few") + (shown == &stats ? "" : "-empty");
          expectClean(gfx, name);
          save(gfx, name);
        }
      }
    }
  }
}

TEST(GameViews, EveryMedalHasATitle) {
  I18N.setLanguage(Language::EN);
  for (int i = 0; i < MEDAL_COUNT; ++i) EXPECT_FALSE(medalTitle(i).empty()) << i;
}
