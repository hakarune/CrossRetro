#include "GameViews.h"

#include <GfxRenderer.h>
#include <I18n.h>

#include <algorithm>
#include <cstdio>
#include <iterator>

#include "MedalArt.h"
#include "ViewParts.h"
#include "fontIds.h"

using namespace viewparts;
using playstats::MedalKind;
using playstats::MEDALS;

namespace gameviews {
namespace {
constexpr int PICTURE_SIDE = 96;
constexpr int MARGIN = 10;
constexpr int GAP = 10;
constexpr int CORNER = 12;
constexpr int BUTTON_HEIGHT = 48;
constexpr const char* UNKNOWN = "-";

struct Stat {
  std::string value;
  const char* caption;
};

int statRowHeight(const GfxRenderer& renderer) {
  return numberHeight(renderer, NUMBER_FONTS[1]) + renderer.getLineHeight(UI_10_FONT_ID);
}

void statRow(const GfxRenderer& renderer, const Box& box, const Stat* stats, const int count) {
  const int width = box.w / count;
  for (int i = 0; i < count; ++i) {
    const Box column{box.x + i * width + 2, box.y, width - 4, box.h};
    const int font = numberFont(renderer, stats[i].value.c_str(), column.w, 1);
    const char* const value = stats[i].value.c_str();
    const int textWidth = renderer.getTextWidth(font, value, EpdFontFamily::BOLD);
    number(renderer, font, column.x + (column.w - textWidth) / 2, box.y, value);
    centered(renderer, UI_10_FONT_ID, column, box.bottom() - renderer.getLineHeight(UI_10_FONT_ID), stats[i].caption);
  }
}

const char* daysCaption(const int days) {
  return days == 1 ? tr(STR_STATS_DAY_IN_A_ROW) : tr(STR_STATS_DAYS_IN_A_ROW);
}

std::string countOf(const uint32_t value, const uint32_t of) {
  char text[24];
  snprintf(text, sizeof(text), "%u / %u", static_cast<unsigned>(value), static_cast<unsigned>(of));
  return text;
}

std::vector<std::string> linesOf(const GfxRenderer& renderer, const int font, const std::string& text, const int width,
                                 const int most, const EpdFontFamily::Style style = EpdFontFamily::REGULAR) {
  if (text.empty() || most < 1) return {};
  return renderer.wrappedText(font, text.c_str(), width, most, style);
}

// How wide the widest word is. One that does not fit is better cut short with
// dots than broken over two lines.
int longestWord(const GfxRenderer& renderer, const int font, const std::string& text) {
  int widest = 0;
  for (size_t at = 0; at < text.size();) {
    const size_t end = std::min(text.find(' ', at), text.size());
    widest = std::max(widest, renderer.getTextWidth(font, text.substr(at, end - at).c_str()));
    at = end + 1;
  }
  return widest;
}

void drawLines(const GfxRenderer& renderer, const int font, const Box& box, const std::vector<std::string>& lines,
               const EpdFontFamily::Style style, const bool middle) {
  int y = box.y;
  for (const auto& text : lines) {
    const int x = middle ? box.x + (box.w - renderer.getTextWidth(font, text.c_str(), style)) / 2 : box.x;
    renderer.drawText(font, x, y, text.c_str(), true, style);
    y += renderer.getLineHeight(font);
  }
}

void message(const GfxRenderer& renderer, const Box& box, const char* text) {
  const auto lines = linesOf(renderer, UI_10_FONT_ID, text, box.w, 6);
  const int height = static_cast<int>(lines.size()) * renderer.getLineHeight(UI_10_FONT_ID);
  drawLines(renderer, UI_10_FONT_ID, Box{box.x, box.y + (box.h - height) / 2, box.w, height}, lines,
            EpdFontFamily::REGULAR, true);
}

void button(const GfxRenderer& renderer, const Box& box, const char* text, const bool black) {
  if (black) {
    renderer.fillRoundedRect(box.x, box.y, box.w, box.h, CORNER, Black);
  } else {
    renderer.drawRoundedRect(box.x, box.y, box.w, box.h, 2, CORNER, true);
  }
  centered(renderer, UI_12_FONT_ID, Box{box.x + 8, box.y, box.w - 16, box.h},
           box.y + (box.h - renderer.getLineHeight(UI_12_FONT_ID)) / 2, text, EpdFontFamily::BOLD, !black);
}

// The picture, or a gamepad for an app that has none.
void drawTilePicture(const GfxRenderer& renderer, const Tile& tile, const int x, const int y, const int size) {
  if (tile.picture()) {
    drawPicture(renderer, tile.picture(), x, y, size);
    return;
  }
  renderer.drawRoundedRect(x, y, size, size, 2, size / 8, true);
  const int w = size * 5 / 8;
  const int h = size * 3 / 8;
  const int left = x + (size - w) / 2;
  const int cy = y + size / 2;
  renderer.drawRoundedRect(left, cy - h / 2, w, h, 2, h / 3, true);
  const int arm = std::max(2, size / 14);
  const int dot = std::max(3, size / 24);
  renderer.fillRect(left + w / 4 - arm, cy - dot / 2, 2 * arm + 1, dot);
  renderer.fillRect(left + w / 4 - dot / 2, cy - arm, dot, 2 * arm + 1);
  renderer.fillRect(left + w * 3 / 4 - dot - 1, cy, dot, dot);
  renderer.fillRect(left + w * 3 / 4 + 1, cy - dot - 1, dot, dot);
}

std::string playedFor(const uint32_t seconds) {
  return seconds < 60 ? "" : medalart::duration(seconds) + " " + tr(STR_GAMES_PLAYED);
}

const char* howTo(const int medal) {
  switch (MEDALS[medal].kind) {
    case MedalKind::Cartridge:
      return tr(STR_GAME_MEDAL_CARTRIDGE_HOW);
    case MedalKind::Disk:
      return tr(STR_GAME_MEDAL_DISK_HOW);
    case MedalKind::Story:
      return tr(STR_GAME_MEDAL_STORY_HOW);
    case MedalKind::LongPlay:
      return tr(STR_MEDAL_LONG_SIT_HOW);
    case MedalKind::NightOwl:
      return tr(STR_GAME_MEDAL_NIGHT_HOW);
    default:
      return nullptr;
  }
}

void face(const GfxRenderer& renderer, const int medal, const bool earned, const int cx, const int cy,
          const int radius) {
  const bool ink = !earned;  // white on an earned medal's black face
  const auto& m = MEDALS[medal];
  const int w = radius * 12 / 20;
  switch (m.kind) {
    case MedalKind::Cartridge: {
      // With its label, and a corner missing at the bottom.
      const int xs[6] = {cx - w, cx + w, cx + w, cx + w - w / 3, cx - w + w / 3, cx - w};
      const int ys[6] = {cy - w, cy - w, cy + w - w / 3, cy + w, cy + w, cy + w - w / 3};
      renderer.fillPolygon(xs, ys, 6, ink);
      renderer.fillRect(cx - w * 2 / 3, cy - w / 3, w * 4 / 3, w * 4 / 5, !ink);
      renderer.fillRect(cx - w * 2 / 3, cy - w * 2 / 3, w * 4 / 3, 2, !ink);
      return;
    }
    case MedalKind::Disk: {
      // The hub, and the slot the head reads through.
      renderer.fillRect(cx - w, cy - w, 2 * w, 2 * w, ink);
      const int r = std::max(3, w / 3);
      renderer.fillRoundedRect(cx - r, cy - w / 4 - r, 2 * r, 2 * r, r, ink ? White : Black);
      const int slot = std::max(3, w / 4);
      renderer.fillRect(cx - slot / 2, cy + w / 3, slot, w / 2, !ink);
      return;
    }
    case MedalKind::Story: {
      // A line of text and the prompt under it.
      renderer.fillRect(cx - w, cy - w * 2 / 3, 2 * w, 3, ink);
      renderer.fillRect(cx - w, cy - w * 2 / 3 + 7, w * 3 / 2, 3, ink);
      const int size = std::max(4, w / 3);
      const int y = cy + w / 3;
      renderer.drawLine(cx - w, y - size, cx - w + size, y, 3, ink);
      renderer.drawLine(cx - w + size, y, cx - w, y + size, 3, ink);
      renderer.fillRect(cx - w + size + 6, y + size - 1, w * 2 / 3, 3, ink);
      return;
    }
    case MedalKind::NightOwl: {
      const int r = radius * 11 / 20;
      renderer.fillRoundedRect(cx - r, cy - r, 2 * r, 2 * r, r, ink ? Black : White);
      const int cut = r * 9 / 10;
      renderer.fillRoundedRect(cx + r / 2 - cut, cy - r / 3 - cut, 2 * cut, 2 * cut, cut, ink ? White : Black);
      return;
    }
    default:
      break;
  }
  const bool hours = m.kind == MedalKind::LongPlay || m.kind == MedalKind::Devoted;
  const std::string text = hours ? medalart::format(StrId::STR_HOURS_FORMAT, m.goal) : std::to_string(m.goal);
  medalart::faceText(renderer, text.c_str(), ink, cx, cy, radius);
}

// The games side by side on a board.
std::vector<Box> shelfOf(const GfxRenderer& renderer, const Box& box, const Model& model) {
  const int smallHeight = renderer.getLineHeight(SMALL_FONT_ID);
  const int width = box.w / MOST_TOP;
  const int room = box.h - 3 * smallHeight - 18;
  const int most = std::min(width - 14, room);
  const int size = most >= PICTURE_SIDE ? PICTURE_SIDE : std::clamp(most, 24, 80);
  const int titleLines = std::clamp((box.h - size - 18 - smallHeight) / smallHeight, 1, 2);
  const int height = size + 14 + (titleLines + 1) * smallHeight;
  const int top = box.y + std::max(0, (box.h - height) / 2);
  const int board = top + size + 4;
  renderer.fillRect(box.x, board, box.w, 4);
  std::vector<Box> places;
  for (size_t i = 0; i < model.top.size(); ++i) {
    const Tile& tile = model.top[i];
    const Box cell{box.x + static_cast<int>(i) * width + 4, top, width - 8, height};
    drawTilePicture(renderer, tile, cell.x + (cell.w - size) / 2, top, size);
    int y = board + 8;
    const Box caption{cell.x - 3, y, cell.w + 6, 0};
    const int captionLines = longestWord(renderer, SMALL_FONT_ID, tile.game.title) > caption.w ? 1 : titleLines;
    const auto lines = linesOf(renderer, SMALL_FONT_ID, tile.game.title, caption.w, captionLines);
    drawLines(renderer, SMALL_FONT_ID, caption, lines, EpdFontFamily::REGULAR, true);
    y += titleLines * smallHeight;
    std::string time = medalart::duration(tile.game.seconds);
    if (renderer.getTextWidth(SMALL_FONT_ID, time.c_str()) > cell.w) {
      time = medalart::format(StrId::STR_HOURS_FORMAT, static_cast<int>(tile.game.seconds / 3600));
    }
    centered(renderer, SMALL_FONT_ID, cell, y, time.c_str());
    places.push_back(cell);
  }
  return places;
}

// One under the other, with a bar for the time.
std::vector<Box> rowsOf(const GfxRenderer& renderer, const Box& box, const std::vector<Tile>& tiles) {
  const int titleHeight = renderer.getLineHeight(UI_10_FONT_ID);
  const int smallHeight = renderer.getLineHeight(SMALL_FONT_ID);
  const int least = titleHeight + smallHeight + 6;
  const int count = std::min<int>(tiles.size(), std::max(1, box.h / least));
  const int step = std::min(box.h / std::max(count, std::min<int>(MOST_TOP, box.h / least)), 104);
  const int top = box.y + (box.h - count * step) / 2;
  std::vector<Box> places;
  for (int i = 0; i < count; ++i) {
    const Tile& tile = tiles[i];
    const Box row{box.x, top + i * step, box.w, step - 6};
    const int size = box.w < 260 ? 0 : row.h >= 80 ? 80 : row.h >= 64 ? 64 : row.h >= 48 ? 48 : row.h;
    if (size > 0) drawTilePicture(renderer, tile, row.x, row.y + (row.h - size) / 2, size);
    const int x = row.x + (size > 0 ? size + 12 : 0);
    const int width = row.right() - x;
    int y = row.y + (row.h - titleHeight - smallHeight) / 2;
    line(renderer, UI_10_FONT_ID, x, y, width, tile.game.title.c_str(), EpdFontFamily::BOLD);
    y += titleHeight;
    const std::string time = medalart::duration(tile.game.seconds);
    renderer.drawText(SMALL_FONT_ID, x, y, time.c_str());
    const int barX = x + std::max(64, renderer.getTextWidth(SMALL_FONT_ID, time.c_str()) + 10);
    if (row.right() - barX >= 30) {
      bar(renderer, Box{barX, y + (smallHeight - 8) / 2, row.right() - barX, 8}, tile.game.seconds,
          tiles[0].game.seconds);
    }
    places.push_back(row);
  }
  return places;
}

void drawStatsPage(const GfxRenderer& renderer, const Box& area, const playstats::PlayStats& stats,
                   const int32_t today) {
  const int rowHeight = statRowHeight(renderer);
  const bool clock = today != playstats::NO_DAY;
  const int streak = stats.streak(today);
  const Stat all[] = {{medalart::duration(stats.totalSeconds()), tr(STR_GAMES_PLAYED)},
                      {std::to_string(stats.gamesPlayed()), tr(STR_GAMES_GAMES)},
                      {clock ? std::to_string(streak) : UNKNOWN, daysCaption(streak)}};
  int y = area.y + 8;
  statRow(renderer, Box{area.x, y, area.w, rowHeight}, all, 3);
  y += rowHeight + 24;
  line(renderer, UI_12_FONT_ID, area.x, y, area.w, tr(STR_GAMES_MOST_PLAYED), EpdFontFamily::BOLD);
  y += renderer.getLineHeight(UI_12_FONT_ID) + 8;
  const Box list{area.x, y, area.w, area.bottom() - y - 8};
  std::vector<Tile> tiles;
  constexpr int ROW = 56;
  for (const int place : stats.mostPlayed()) {
    if (static_cast<int>(tiles.size()) >= std::min(10, list.h / ROW)) break;
    Tile tile;
    tile.game = stats.games()[place];
    tiles.push_back(std::move(tile));
  }
  if (tiles.empty()) {
    message(renderer, list, tr(STR_GAMES_TOP_EMPTY));
    return;
  }
  for (size_t i = 0; i < tiles.size(); ++i) {
    const int top = y + static_cast<int>(i) * ROW;
    const std::string time = medalart::duration(tiles[i].game.seconds);
    const int width = renderer.getTextWidth(UI_10_FONT_ID, time.c_str());
    line(renderer, UI_10_FONT_ID, area.x, top, area.w - width - 12, tiles[i].game.title.c_str());
    renderer.drawText(UI_10_FONT_ID, area.right() - width, top, time.c_str());
    bar(renderer, Box{area.x, top + renderer.getLineHeight(UI_10_FONT_ID) + 4, area.w, 10}, tiles[i].game.seconds,
        tiles[0].game.seconds);
  }
}

void drawMedalsPage(const GfxRenderer& renderer, const Box& area, const playstats::PlayStats& stats,
                    const int32_t today, const bool machines) {
  constexpr int COLUMNS = 3;
  std::vector<int> shown;
  for (int i = 0; i < playstats::MEDAL_COUNT; ++i) {
    if (stats.earned(i) || playstats::PlayStats::possible(i, machines)) shown.push_back(i);
  }
  const int rows = (static_cast<int>(shown.size()) + COLUMNS - 1) / COLUMNS;
  const int titleHeight = renderer.getLineHeight(UI_10_FONT_ID);
  const int noteHeight = renderer.getLineHeight(SMALL_FONT_ID);
  const int cellWidth = area.w / COLUMNS;
  const int cellHeight = area.h / rows;
  const int size = std::clamp(cellHeight - titleHeight - noteHeight - 14, 28, 88);
  for (size_t i = 0; i < shown.size(); ++i) {
    const int medal = shown[i];
    const bool earned = stats.earned(medal);
    const Box cell{area.x + static_cast<int>(i) % COLUMNS * cellWidth + 3,
                   area.y + static_cast<int>(i) / COLUMNS * cellHeight, cellWidth - 6, cellHeight};
    int y = cell.y + (cell.h - size - titleHeight - noteHeight - 4) / 2;
    drawMedal(renderer, medal, earned, cell.x + (cell.w - size) / 2, y, size);
    y += size + 4;
    centered(renderer, UI_10_FONT_ID, cell, y, medalTitle(medal).c_str(),
             earned ? EpdFontFamily::BOLD : EpdFontFamily::REGULAR);
    y += titleHeight;
    const char* how = howTo(medal);
    const int32_t day = stats.earnedDay(medal);
    std::string note;
    if (earned) {
      if (day != playstats::NO_DAY) note = medalart::date(day);
    } else {
      note = how ? std::string(how) : countOf(stats.medalProgress(medal, today), MEDALS[medal].goal);
    }
    if (!note.empty()) centered(renderer, SMALL_FONT_ID, cell, y, note.c_str());
  }
}
}  // namespace

void drawPicture(const GfxRenderer& renderer, const uint8_t* bits, const int x, const int y, const int size) {
  const auto inked = [bits](const int px, const int py) {
    return bits[py * (PICTURE_SIDE / 8) + px / 8] >> (7 - px % 8) & 1;
  };
  for (int row = 0; row < size; ++row) {
    const int top = row * PICTURE_SIDE / size;
    const int bottom = std::max(top + 1, (row + 1) * PICTURE_SIDE / size);
    for (int column = 0; column < size; ++column) {
      const int left = column * PICTURE_SIDE / size;
      const int right = std::max(left + 1, (column + 1) * PICTURE_SIDE / size);
      int ink = 0;
      for (int py = top; py < bottom; ++py) {
        for (int px = left; px < right; ++px) ink += inked(px, py);
      }
      if (2 * ink >= (bottom - top) * (right - left)) renderer.drawPixel(x + column, y + row);
    }
  }
}

void drawMedal(const GfxRenderer& renderer, const int medal, const bool earned, const int x, const int y,
               const int size) {
  const MedalKind kind = MEDALS[medal].kind;
  const auto shape = kind == MedalKind::Games    ? medalart::Shape::Ribbon
                     : kind == MedalKind::Hours  ? medalart::Shape::Clock
                     : kind == MedalKind::Streak ? medalart::Shape::Star
                                                 : medalart::Shape::Plaque;
  medalart::drawShape(renderer, shape, earned, x, y, size, [&](const int cx, const int cy, const int radius) {
    face(renderer, medal, earned, cx, cy, radius);
  });
}

std::string medalTitle(const int medal) {
  const auto& m = MEDALS[medal];
  switch (m.kind) {
    case MedalKind::Games:
      return m.goal == 1 ? tr(STR_GAME_MEDAL_FIRST) : medalart::format(StrId::STR_GAME_MEDAL_GAMES, m.goal);
    case MedalKind::Hours:
      return m.goal == 1 ? tr(STR_MEDAL_FIRST_HOUR) : medalart::format(StrId::STR_MEDAL_HOURS, m.goal);
    case MedalKind::Streak:
      return medalart::format(StrId::STR_MEDAL_DAYS, m.goal);
    case MedalKind::Cartridge:
      return tr(STR_GAME_MEDAL_CARTRIDGE);
    case MedalKind::Disk:
      return tr(STR_GAME_MEDAL_DISK);
    case MedalKind::Story:
      return tr(STR_GAME_MEDAL_STORY);
    case MedalKind::AllMachines:
      return tr(STR_GAME_MEDAL_ALL);
    case MedalKind::LongPlay:
      return tr(STR_GAME_MEDAL_LONG);
    case MedalKind::Devoted:
      return tr(STR_GAME_MEDAL_DEVOTED);
    case MedalKind::NightOwl:
      return tr(STR_MEDAL_NIGHT_OWL);
  }
  return "";
}

void drawResume(const GfxRenderer& renderer, const Box box, const Model& model, const bool pressable) {
  if (model.last.empty()) {
    message(renderer, box, tr(STR_GAMES_RESUME_EMPTY));
    return;
  }
  const Tile& tile = model.last.front();
  const int titleHeight = renderer.getLineHeight(UI_12_FONT_ID);
  const int lineHeight = renderer.getLineHeight(UI_10_FONT_ID);
  std::vector<std::string> facts;
  if (!tile.machine.empty()) facts.push_back(tile.machine);
  const std::string played = playedFor(tile.game.seconds);
  if (!played.empty()) facts.push_back(played);

  const bool beside = box.w >= 300 && box.w > box.h * 5 / 4;
  const int buttonHeight = pressable ? (beside && box.h < 170 ? 36 : 44) : 0;
  const int below = buttonHeight > 0 ? buttonHeight + 12 : 0;
  if (beside) {
    const int size = PICTURE_SIDE;
    const Box text{box.x + size + 20, box.y, box.w - size - 20, box.h - below};
    const int most = std::clamp((text.h - static_cast<int>(facts.size()) * lineHeight) / titleHeight, 1, 2);
    const auto title = linesOf(renderer, UI_12_FONT_ID, tile.game.title, text.w, most, EpdFontFamily::BOLD);
    const int textHeight =
        static_cast<int>(title.size()) * titleHeight + 2 + static_cast<int>(facts.size()) * lineHeight;
    const int blockHeight = std::max(size, textHeight + (below > 0 ? below : 0));
    const int top = box.y + std::max(0, (box.h - blockHeight) / 2);
    drawTilePicture(renderer, tile, box.x + 4, top + (blockHeight - size) / 2, size);
    int y = below > 0 ? top : top + (blockHeight - textHeight) / 2;
    drawLines(renderer, UI_12_FONT_ID, Box{text.x, y, text.w, 0}, title, EpdFontFamily::BOLD, false);
    y += static_cast<int>(title.size()) * titleHeight + 2;
    for (const auto& fact : facts) {
      line(renderer, UI_10_FONT_ID, text.x, y, text.w, fact.c_str());
      y += lineHeight;
    }
    if (below > 0) {
      button(renderer, Box{text.x, top + blockHeight - buttonHeight, text.w, buttonHeight}, tr(STR_RESUME), true);
    }
    return;
  }

  const int factsHeight = static_cast<int>(facts.size()) * lineHeight;
  const int least = titleHeight + factsHeight + below + 14;
  // Twice as large where there is a lot of room; anything between would blur its dots.
  const int size = box.w >= 2 * PICTURE_SIDE && box.h - least - titleHeight >= 2 * PICTURE_SIDE ? 2 * PICTURE_SIDE
                   : std::min(box.w, box.h - least) >= PICTURE_SIDE                             ? PICTURE_SIDE
                                                                    : std::clamp(box.h - least, 32, 64);
  const int most = std::clamp((box.h - size - 14 - factsHeight - below) / titleHeight, 1, 3);
  const auto title = linesOf(renderer, UI_12_FONT_ID, tile.game.title, box.w, most, EpdFontFamily::BOLD);
  const int height = size + 14 + static_cast<int>(title.size()) * titleHeight + factsHeight + below;
  int y = box.y + std::max(0, (box.h - height) / 2);
  drawTilePicture(renderer, tile, box.x + (box.w - size) / 2, y, size);
  y += size + 14;
  drawLines(renderer, UI_12_FONT_ID, Box{box.x, y, box.w, 0}, title, EpdFontFamily::BOLD, true);
  y += static_cast<int>(title.size()) * titleHeight;
  for (const auto& fact : facts) {
    centered(renderer, UI_10_FONT_ID, box, y, fact.c_str());
    y += lineHeight;
  }
  if (below > 0) {
    const int width = std::min(box.w, 260);
    button(renderer, Box{box.x + (box.w - width) / 2, y + 12, width, buttonHeight}, tr(STR_RESUME), true);
  }
}

std::vector<Box> drawTop(const GfxRenderer& renderer, const Box box, const Model& model) {
  if (model.top.empty()) {
    message(renderer, box, tr(STR_GAMES_TOP_EMPTY));
    return {};
  }
  // Five pictures side by side need the width; a tall place has room for whole titles instead.
  if (box.w >= 380 && box.h < 330) return shelfOf(renderer, box, model);
  return rowsOf(renderer, box, model.top);
}

void drawMedals(const GfxRenderer& renderer, const Box box, const Model& model) {
  const bool earned = model.newestMedal >= 0;
  const int shown = earned ? model.newestMedal : model.nextMedal;
  if (shown < 0) return;
  const int titleHeight = renderer.getLineHeight(UI_12_FONT_ID);
  const int lineHeight = renderer.getLineHeight(UI_10_FONT_ID);
  const bool hasNext = model.nextMedal >= 0;
  constexpr int BAR_HEIGHT = 8;
  const std::string title = earned ? medalTitle(shown) : std::string(tr(STR_MEDAL_NONE));
  const std::string all = countOf(model.medals, model.medalsToEarn);
  const int nextHeight = hasNext ? lineHeight + 4 + BAR_HEIGHT : 0;
  const auto drawNext = [&](const int x, int y, const int width) {
    if (!hasNext) return;
    const uint32_t goal = MEDALS[model.nextMedal].goal;
    const std::string count = countOf(model.nextProgress, goal);
    const int countWidth = renderer.getTextWidth(UI_10_FONT_ID, count.c_str());
    char next[96];
    snprintf(next, sizeof(next), tr(STR_MEDAL_NEXT), medalTitle(model.nextMedal).c_str());
    if (width < 200) {
      line(renderer, UI_10_FONT_ID, x, y, width, next);
    } else {
      line(renderer, UI_10_FONT_ID, x, y, width - countWidth - 12, next);
      renderer.drawText(UI_10_FONT_ID, x + width - countWidth, y, count.c_str());
    }
    y += lineHeight + 4;
    bar(renderer, Box{x, y, width, BAR_HEIGHT}, model.nextProgress, goal);
  };

  if (box.w >= 300 && box.w > box.h) {
    const int size = std::clamp(box.h, 48, 112);
    const int x = box.x + size + 16;
    const int width = box.right() - x;
    const int height = titleHeight + nextHeight + (hasNext ? 4 : 0);
    const bool counted = box.h >= height + lineHeight;
    int y = box.y + (box.h - height - (counted ? lineHeight : 0)) / 2;
    drawMedal(renderer, shown, earned, box.x + 2, box.y + (box.h - size) / 2, size);
    line(renderer, UI_12_FONT_ID, x, y, width, title.c_str(), EpdFontFamily::BOLD);
    y += titleHeight;
    if (counted) {
      line(renderer, UI_10_FONT_ID, x, y, width, (all + " " + tr(STR_GAMES_MEDALS)).c_str());
      y += lineHeight;
    }
    drawNext(x, y + 4, width);
    return;
  }

  const int rest = titleHeight + lineHeight + nextHeight + 24;
  const int size = std::clamp(std::min(box.w * 3 / 5, box.h - rest), 40, 170);
  int y = box.y + std::max(0, (box.h - size - rest) / 2);
  drawMedal(renderer, shown, earned, box.x + (box.w - size) / 2, y, size);
  y += size + 12;
  centered(renderer, UI_12_FONT_ID, box, y, title.c_str(), EpdFontFamily::BOLD);
  y += titleHeight;
  centered(renderer, UI_10_FONT_ID, box, y, (all + " " + tr(STR_GAMES_MEDALS)).c_str());
  y += lineHeight + 12;
  const int width = std::min(box.w, 320);
  drawNext(box.x + (box.w - width) / 2, y, width);
}

HomeLayout layoutHome(const GfxRenderer& renderer, const Box area) {
  HomeLayout out;
  const int x = area.x + MARGIN;
  const int width = area.w - 2 * MARGIN;
  const int totals = statRowHeight(renderer);
  const int heading = renderer.getLineHeight(UI_12_FONT_ID);
  const int least = 150 + totals + 160 + heading + 84 + BUTTON_HEIGHT + 4 * GAP;
  const int spare = std::max(0, area.h - least);
  const int resume = 150 + std::min(70, spare / 3);
  const int top = 160 + heading + std::min(50, spare / 4);
  // A small screen does without the numbers, which the stats page has too.
  const bool counted = area.h >= least;
  const int used = resume + (counted ? totals : 0) + top + 84 + BUTTON_HEIGHT;
  const int gap = std::max(6, (area.h - used) / (counted ? 5 : 4));
  int y = area.y + gap / 2;
  out.resume = Box{x, y, width, resume};
  y += resume + gap;
  if (counted) {
    out.totals = Box{x, y, width, totals};
    y += totals + gap;
  }
  out.top = Box{x, y, width, top};
  y += top + gap;
  out.medals = Box{x, y, width, 84};
  y += 84 + gap;
  out.menu = Box{x + width - BUTTON_HEIGHT - 8, y, BUTTON_HEIGHT + 8, BUTTON_HEIGHT};
  out.allGames = Box{x, y, width - out.menu.w - GAP, BUTTON_HEIGHT};
  return out;
}

std::vector<Box> drawHome(const GfxRenderer& renderer, const HomeLayout& layout, const Model& model,
                          const Spot selected) {
  const auto card = [&](const Box& box, const bool chosen) {
    renderer.drawRoundedRect(box.x, box.y, box.w, box.h, chosen ? 5 : 1, CORNER, true);
    return Box{box.x + 12, box.y + 10, box.w - 24, box.h - 20};
  };
  drawResume(renderer, card(layout.resume, selected == Spot::Resume), model, true);

  if (layout.totals.w > 0) {
    const Stat all[] = {{medalart::duration(model.totalSeconds), tr(STR_GAMES_PLAYED)},
                        {std::to_string(model.gamesPlayed), tr(STR_GAMES_GAMES)},
                        {model.clockKnown ? std::to_string(model.streak) : UNKNOWN, daysCaption(model.streak)}};
    statRow(renderer, layout.totals, all, 3);
  }

  const int heading = renderer.getLineHeight(UI_12_FONT_ID);
  line(renderer, UI_12_FONT_ID, layout.top.x, layout.top.y, layout.top.w, tr(STR_GAMES_MOST_PLAYED),
       EpdFontFamily::BOLD);
  const auto places = drawTop(
      renderer, Box{layout.top.x, layout.top.y + heading + 4, layout.top.w, layout.top.h - heading - 4}, model);
  const int chosen = static_cast<int>(selected) - static_cast<int>(Spot::Top);
  if (chosen >= 0 && chosen < static_cast<int>(places.size())) {
    const Box& box = places[chosen];
    renderer.drawRoundedRect(box.x - 3, box.y - 3, box.w + 6, box.h + 6, 3, 6, true);
  }

  drawMedals(renderer, card(layout.medals, selected == Spot::Medals), model);

  button(renderer, layout.allGames, tr(STR_GAMES_ALL), selected == Spot::AllGames);
  const Box& menu = layout.menu;
  const bool onMenu = selected == Spot::Menu;
  if (onMenu) {
    renderer.fillRoundedRect(menu.x, menu.y, menu.w, menu.h, CORNER, Black);
  } else {
    renderer.drawRoundedRect(menu.x, menu.y, menu.w, menu.h, 2, CORNER, true);
  }
  constexpr int LINE_WIDTH = 26;
  for (int i = -1; i <= 1; ++i) {
    renderer.fillRect(menu.x + (menu.w - LINE_WIDTH) / 2, menu.y + menu.h / 2 - 1 + i * 9, LINE_WIDTH, 3, !onMenu);
  }
  return places;
}

void drawPage(const GfxRenderer& renderer, const Box area, const playstats::PlayStats& stats, const int32_t today,
              const bool machines, const int page) {
  const Box body{area.x + 16, area.y, area.w - 32, area.h - readingviews::PAGER_HEIGHT};
  if (page == 0) {
    drawStatsPage(renderer, body, stats, today);
  } else {
    drawMedalsPage(renderer, body, stats, today, machines);
  }
  const Box pager{area.x, body.bottom(), area.w, readingviews::PAGER_HEIGHT};
  const int cy = pager.y + pager.h / 2;
  centered(renderer, UI_10_FONT_ID, pager, cy - renderer.getLineHeight(UI_10_FONT_ID) / 2,
           countOf(page + 1, PAGE_COUNT).c_str());
  constexpr int ARROW = 9;
  for (const int side : {-1, 1}) {
    const int tip = side < 0 ? pager.x + pager.w / 4 : pager.right() - pager.w / 4;
    renderer.drawLine(tip, cy, tip - side * ARROW, cy - ARROW, 2, true);
    renderer.drawLine(tip, cy, tip - side * ARROW, cy + ARROW, 2, true);
  }
}

}  // namespace gameviews
