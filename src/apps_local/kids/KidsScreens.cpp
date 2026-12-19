#include "KidsScreens.h"

#include <cstdio>

#include "../ui/ToyboxFormat.h"

namespace kidsui {

namespace {

void chrome(toybox::Screen& screen, const char* title, const char* rightLabel, const int16_t gap) {
  fui::HeaderProps header;
  header.title = title;
  header.rightLabel = rightLabel;
  // rightLabel is drawn with subtitleText, whose default is black on the black
  // band (Jaipur's discovery; see Tic Tac Toe's toyboxChrome).
  header.subtitleText = fui::TextStyle{};
  header.subtitleText.font = toybox::kUiFont;
  header.subtitleText.color = fui::Color::White;
  header.subtitleText.align = fui::TextAlign::Right;
  header.borderEdges = fui::EdgesNone;
  toybox::absoluteChrome(screen);
  toybox::headerBand(screen, header);
  screen.insetContent(fui::Insets{gap, toybox::kMargin, toybox::kMargin, toybox::kMargin});
}

const char* rowLabel(const MenuRow row) {
  switch (row) {
    case MenuRow::Play:
      return "PLAY";
    case MenuRow::Level:
      return "LEVEL";
    case MenuRow::Pass:
      return "2 PLAYERS";
    case MenuRow::Nearby:
      return "PLAY NEARBY";
    case MenuRow::HowTo:
      return "HOW TO PLAY";
    case MenuRow::Count:
      break;
  }
  return "";
}

}  // namespace

int menuRows(const MenuModel& model, MenuRow* rows) {
  int n = 0;
  rows[n++] = MenuRow::Play;
  rows[n++] = MenuRow::Level;
  if (model.pass) rows[n++] = MenuRow::Pass;
  if (model.nearby) rows[n++] = MenuRow::Nearby;
  rows[n++] = MenuRow::HowTo;
  return n;
}

void buildMenu(toybox::Screen& screen, const MenuModel& model) {
  chrome(screen, model.title, nullptr, static_cast<int16_t>(toybox::kGutter * 3));

  const fui::Rect record = screen.takeTop(26);
  if (model.record != nullptr && model.record[0] != '\0') {
    line(screen, record, model.record, toybox::kTileFont, fui::TextAlign::Left);
  }
  screen.target().fill(fui::makeRect(record.x, static_cast<int16_t>(record.bottom() + 6), record.width, toybox::kRule),
                       fui::Paint::solid(fui::Color::Black));

  MenuRow order[static_cast<int>(MenuRow::Count)];
  const int count = menuRows(model, order);
  fui::ListItem items[static_cast<int>(MenuRow::Count)] = {};
  for (int i = 0; i < count; ++i) {
    items[i].label = rowLabel(order[i]);
    items[i].actionValue = static_cast<int16_t>(order[i]);
    if (order[i] == MenuRow::Play) items[i].subtitle = model.playSubtitle;
    if (order[i] == MenuRow::Level) items[i].value = model.levelLabel;
    if (order[i] == MenuRow::Pass) items[i].subtitle = "PASS AND PLAY";
    if (order[i] == MenuRow::Nearby) items[i].subtitle = "TWO DEVICES";
  }
  fui::ListProps list;
  list.items = items;
  list.count = static_cast<uint16_t>(count);
  list.selectedIndex = static_cast<int16_t>(model.selected < 0 ? 0 : model.selected);
  list.action = ActionMenuRow;
  const int16_t listHeight =
      static_cast<int16_t>(count * toybox::kRowHeight + (count - 1) * toybox::kGutter / 2 + toybox::kGutter);
  const fui::Rect content = screen.contentRect();
  const int16_t listTop = static_cast<int16_t>(content.bottom() - listHeight);
  screen.list(list, listHeight, fui::LayoutAnchor::Bottom);

  // The front door's picture, between the rule and the rows: one of the game's
  // own cards, as large as the room allows up to twice its drawn size.
  if (model.picture < 0) return;
  const int16_t areaTop = static_cast<int16_t>(record.bottom() + 6 + toybox::kRule + toybox::kGutter);
  const int16_t room = static_cast<int16_t>(listTop - areaTop - toybox::kGutter);
  int16_t side = static_cast<int16_t>(kidsart::kCardSide * 2);
  if (side > room) side = room;
  if (side < 48) return;
  const fui::Rect art = fui::makeRect(static_cast<int16_t>(content.x + (content.width - side) / 2),
                                      static_cast<int16_t>(areaTop + (room - side) / 2), side, side);
  if (model.picture == kOldMaidCard) {
    picture(screen, art, kidsart::oldMaidBits(), kidsart::kCardSide, kidsart::kCardSide);
  } else {
    picture(screen, art, kidsart::cardBits(model.picture), kidsart::kCardSide, kidsart::kCardSide);
  }
}

void buildHowTo(toybox::Screen& screen, const char* title, const HowToModel& model) {
  const int count = model.count < 1 ? 1 : model.count;
  const int page = model.page < 0 ? 0 : (model.page >= count ? count - 1 : model.page);
  char progress[toybox::kSlashCounterChars];
  std::snprintf(progress, sizeof(progress), "%d/%d", page + 1, count);
  chrome(screen, title, progress, static_cast<int16_t>(toybox::kGutter * 3));

  fui::ButtonProps next;
  next.label = page + 1 < count ? "NEXT" : "GOT IT";
  next.action = ActionHowToNext;
  screen.button(next, screen.takeBottom(toybox::kPillHeight, toybox::kGutter));

  if (model.pages == nullptr || model.count < 1) return;
  const fui::Rect area = screen.body();
  line(screen, fui::makeRect(area.x, area.y, area.width, static_cast<int16_t>(area.height)), model.pages[page],
       toybox::kBodyFont, fui::TextAlign::Center, 9);
}

fui::Rect buildResult(toybox::Screen& screen, const ResultModel& model) {
  fui::HeaderProps header;
  header.title = model.headline;
  header.borderEdges = fui::EdgesNone;
  toybox::headerBand(screen, header);
  screen.insetContent(fui::Insets{toybox::kGutter, toybox::kMargin, toybox::kMargin, toybox::kMargin});

  // PLAY AGAIN over DONE, the pair every finished game in this fork offers.
  fui::ButtonProps done;
  done.label = "DONE";
  done.action = ActionDone;
  screen.button(done, screen.takeBottom(toybox::kPillHeight, toybox::kGutter));
  fui::ButtonProps again;
  again.label = "PLAY AGAIN";
  again.action = ActionAgain;
  screen.button(again, screen.takeBottom(toybox::kPillHeight, toybox::kGutter));

  if (model.line != nullptr && model.line[0] != '\0') {
    line(screen, screen.takeTop(36, toybox::kGutter), model.line, toybox::kUiFont);
  }
  return screen.body();
}

void buildPass(toybox::Screen& screen, const PassModel& model) {
  chrome(screen, model.title, nullptr, static_cast<int16_t>(toybox::kGutter * 3));
  fui::ButtonProps ready;
  ready.label = "READY";
  ready.action = ActionReady;
  screen.button(ready, screen.takeBottom(toybox::kPillHeight, toybox::kGutter));

  const fui::Rect area = screen.body();
  char who[48];
  std::snprintf(who, sizeof(who), "%s'S TURN", model.who);
  line(screen, fui::makeRect(area.x, static_cast<int16_t>(area.y + area.height / 3), area.width, 60), who,
       toybox::kDisplayFont);
  line(screen, fui::makeRect(area.x, static_cast<int16_t>(area.y + area.height / 3 + 80), area.width, 90),
       "PASS THE DEVICE, AND NO PEEKING! TAP READY WHEN IT IS IN THE RIGHT HANDS.", toybox::kBodyFont,
       fui::TextAlign::Center, 3);
  // The whole body is the READY button too: a small child aims at the middle.
  screen.frame().hit(area, ActionReady, 0);
}

void playChrome(toybox::Screen& screen, const char* title, const char* rightLabel) {
  chrome(screen, title, rightLabel, static_cast<int16_t>(toybox::kGutter * 2));
}

void statusPill(toybox::Screen& screen, const char* label) {
  fui::ButtonProps status;
  status.label = label;
  status.action = fui::NO_ACTION;
  status.borderEdges = fui::EdgesNone;
  screen.button(status, screen.takeBottom(toybox::kPillHeight, toybox::kGutter));
}

void actionPill(toybox::Screen& screen, const char* label, const fui::ActionId action, const int16_t value) {
  fui::ButtonProps button;
  button.label = label;
  button.action = action;
  button.value = value;
  screen.button(button, screen.takeBottom(toybox::kPillHeight, toybox::kGutter));
}

void line(toybox::Screen& screen, const fui::Rect& rect, const char* text, const fui::FontId font,
          const fui::TextAlign align, const uint8_t maxLines) {
  fui::TextStyle style;
  style.font = font;
  style.align = align;
  style.maxLines = maxLines;
  screen.target().text(rect, text, style);
}

void cardFace(toybox::Screen& screen, const fui::Rect& rect, const int card, const bool label) {
  const fui::Paint ink = fui::Paint::solid(fui::Color::Black);
  screen.target().fill(rect, fui::Paint::solid(fui::Color::White));
  const int16_t frame = rect.width >= 70 ? 3 : 2;
  screen.target().stroke(rect, ink, frame);

  // A name under the picture only when the card is tall enough for both: a name
  // squeezed under a picture shrunk to fit it helps nobody.
  const bool named = label && rect.width >= 96 && rect.height >= 120;
  const int16_t nameH = named ? 22 : 0;
  const int16_t pad = static_cast<int16_t>(frame + 3);
  const fui::Rect art =
      fui::makeRect(static_cast<int16_t>(rect.x + pad), static_cast<int16_t>(rect.y + pad),
                    static_cast<int16_t>(rect.width - pad * 2), static_cast<int16_t>(rect.height - pad * 2 - nameH));
  const uint8_t* bits = card == kOldMaidCard ? kidsart::oldMaidBits() : kidsart::cardBits(card);
  picture(screen, art, bits, kidsart::kCardSide, kidsart::kCardSide);
  if (named) {
    const char* name = card == kOldMaidCard ? "OLD MAID" : kidsart::cardLabel(card);
    line(screen,
         fui::makeRect(rect.x, static_cast<int16_t>(rect.bottom() - pad - nameH), rect.width,
                       static_cast<int16_t>(nameH)),
         name, toybox::kTileFont);
  }
}

void cardBack(toybox::Screen& screen, const fui::Rect& rect, const kidsart::Back back) {
  const fui::Paint ink = fui::Paint::solid(fui::Color::Black);
  screen.target().fill(rect, fui::Paint::solid(fui::Color::White));
  const int16_t inset = rect.width >= 70 ? 5 : 3;
  fui::BitmapRef bitmap;
  bitmap.data = kidsart::backBits(back);
  bitmap.width = kidsart::kBackWidth;
  bitmap.height = kidsart::kBackHeight;
  bitmap.format = fui::BitmapFormat::BW1;
  const fui::Rect inner =
      fui::makeRect(static_cast<int16_t>(rect.x + inset), static_cast<int16_t>(rect.y + inset),
                    static_cast<int16_t>(rect.width - inset * 2), static_cast<int16_t>(rect.height - inset * 2));
  screen.target().bitmap(inner, bitmap, fui::BitmapMode::Cover, ink);
  screen.target().stroke(rect, ink, rect.width >= 70 ? 3 : 2);
}

void cardMark(toybox::Screen& screen, const fui::Rect& rect) {
  const int16_t out = 5;
  screen.target().stroke(
      fui::makeRect(static_cast<int16_t>(rect.x - out), static_cast<int16_t>(rect.y - out),
                    static_cast<int16_t>(rect.width + out * 2), static_cast<int16_t>(rect.height + out * 2)),
      fui::Paint::solid(fui::Color::Black), 4);
}

void cardGap(toybox::Screen& screen, const fui::Rect& rect) {
  screen.target().fill(rect, fui::Paint::dither(fui::Color::LightGray));
}

namespace {

struct GridFit {
  int columns;
  int width;
  int height;
  int gap;
};

GridFit fitGrid(const fui::Rect& area, const int count, const int maxColumns) {
  GridFit best{1, 0, 0, 10};
  const int n = count < 1 ? 1 : count;
  for (int columns = 1; columns <= maxColumns && columns <= n; ++columns) {
    const int rows = (n + columns - 1) / columns;
    const int gap = 10;
    int width = (area.width - gap * (columns - 1)) / columns;
    const int height = (area.height - gap * (rows - 1)) / rows;
    if (width * 4 / 3 > height) width = height * 3 / 4;
    if (width > best.width) best = GridFit{columns, width, width * 4 / 3, gap};
  }
  return best;
}

}  // namespace

fui::Rect cardGrid(const fui::Rect& area, const int index, const int count, const int maxColumns) {
  const GridFit fit = fitGrid(area, count, maxColumns);
  const int rows = (count + fit.columns - 1) / fit.columns;
  const int row = index / fit.columns;
  // The last row is centred on its own, so a short row sits under the middle.
  const int inRow = row == rows - 1 ? count - row * fit.columns : fit.columns;
  const int rowWidth = inRow * fit.width + (inRow - 1) * fit.gap;
  const int blockHeight = rows * fit.height + (rows - 1) * fit.gap;
  const int left = area.x + (area.width - rowWidth) / 2;
  const int top = area.y + (area.height - blockHeight) / 2;
  return fui::makeRect(static_cast<int16_t>(left + (index % fit.columns) * (fit.width + fit.gap)),
                       static_cast<int16_t>(top + row * (fit.height + fit.gap)), static_cast<int16_t>(fit.width),
                       static_cast<int16_t>(fit.height));
}

int cardGridAt(const fui::Rect& area, const int count, const int maxColumns, const int x, const int y) {
  for (int i = 0; i < count; ++i) {
    const fui::Rect card = cardGrid(area, i, count, maxColumns);
    if (x >= card.x - 5 && x < card.x + card.width + 5 && y >= card.y - 5 && y < card.y + card.height + 5) return i;
  }
  return -1;
}

const char* article(const char* word) {
  if (word == nullptr) return "A";
  switch (word[0]) {
    case 'A':
    case 'E':
    case 'I':
    case 'O':
    case 'U':
      return "AN";
    default:
      return "A";
  }
}

void picture(toybox::Screen& screen, const fui::Rect& rect, const uint8_t* bits, const int width, const int height) {
  if (bits == nullptr) return;
  fui::BitmapRef bitmap;
  bitmap.data = bits;
  bitmap.width = static_cast<uint16_t>(width);
  bitmap.height = static_cast<uint16_t>(height);
  bitmap.format = fui::BitmapFormat::BW1;
  screen.target().bitmap(rect, bitmap, fui::BitmapMode::Contain, fui::Paint::solid(fui::Color::Black));
}

void stroke(toybox::Screen& screen, const int x0, const int y0, const int x1, const int y1, const int weight) {
  const int dx = x1 > x0 ? x1 - x0 : x0 - x1;
  const int dy = y1 > y0 ? y1 - y0 : y0 - y1;
  const int steps = dx > dy ? dx : dy;
  const fui::Paint ink = fui::Paint::solid(fui::Color::Black);
  for (int step = 0; step <= steps; ++step) {
    const int x = x0 + (x1 - x0) * step / (steps == 0 ? 1 : steps);
    const int y = y0 + (y1 - y0) * step / (steps == 0 ? 1 : steps);
    screen.target().fill(fui::makeRect(static_cast<int16_t>(x - weight / 2), static_cast<int16_t>(y - weight / 2),
                                       static_cast<int16_t>(weight), static_cast<int16_t>(weight)),
                         ink);
  }
}

}  // namespace kidsui
