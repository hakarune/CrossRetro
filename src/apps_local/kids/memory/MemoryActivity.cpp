#include "MemoryActivity.h"

#include <Memory.h>

#include <cstdio>

#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

const char* const kHowTo[] = {
    "ALL THE CARDS ARE FACE DOWN. EVERY PICTURE IS ON TWO OF THEM.",
    "TAP TWO CARDS TO TURN THEM OVER. IF THEY MATCH, THEY ARE YOURS AND YOU GO AGAIN.",
    "IF THEY DO NOT MATCH, THEY STAY UP UNTIL THE NEXT CARD IS TURNED. REMEMBER WHERE THEY WERE!",
    "WHOEVER HAS THE MOST PAIRS AT THE END WINS. THE LEVEL SETS HOW MANY CARDS, AND HOW WELL THE DEVICE REMEMBERS.",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "MATCHING PAIRS";
  spec.levels[0] = "6 PAIRS";
  spec.levels[1] = "8 PAIRS";
  spec.levels[2] = "15 PAIRS";
  spec.howTo = kHowTo;
  spec.howToCount = 4;
  spec.vsDevice = true;
  spec.pass = true;
  spec.nearby = true;
  spec.linkId = linkplay::GameId::Memory;
  spec.levelSlot = 0;
  spec.picture = 13;  // the rabbit
  return spec;
}();

}  // namespace

std::unique_ptr<Activity> MemoryActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<MemoryActivity>(renderer, mappedInput);
}

const kids::Spec& MemoryActivity::spec() const { return kSpec; }

void MemoryActivity::newGame() {
  memory::deal(game, level, rng);
  brain.reset();
}

void MemoryActivity::turnOver(const int at) {
  if (memory::flip(game, at) == memory::Flip::Refused) return;
  if (mode == kids::Mode::Device) brain.see(game, at, level, rng);
  changed();
}

bool MemoryActivity::autoStepDue() const {
  return mode == kids::Mode::Device && game.dealt != 0 && !memory::over(game) && game.turn == 1;
}

uint32_t MemoryActivity::autoStepDelayMs() const {
  // Longer while the player's own miss is still showing, so they see it.
  return game.peek[0] != memory::kNone && game.up[0] == memory::kNone ? 2200 : 1300;
}

void MemoryActivity::autoStep() {
  const int at = brain.choose(game, rng);
  if (at < 0) return;
  if (memory::flip(game, at) != memory::Flip::Refused) brain.see(game, at, level, rng);
}

fui::Rect MemoryActivity::cardRect(const fui::Rect& area, const int at) const {
  const int columns = game.columns < 1 ? 1 : game.columns;
  const int rows = game.rows < 1 ? 1 : game.rows;
  const int gap = columns >= 5 ? 8 : 12;
  // Cards a little taller than wide, as large as the table allows.
  int width = (area.width - gap * (columns - 1)) / columns;
  int height = (area.height - gap * (rows - 1)) / rows;
  if (height > width * 4 / 3) height = width * 4 / 3;
  if (width > height) width = height;
  const int left = area.x + (area.width - (width * columns + gap * (columns - 1))) / 2;
  const int top = area.y + (area.height - (height * rows + gap * (rows - 1))) / 2;
  return fui::makeRect(static_cast<int16_t>(left + (at % columns) * (width + gap)),
                       static_cast<int16_t>(top + (at / columns) * (height + gap)), static_cast<int16_t>(width),
                       static_cast<int16_t>(height));
}

void MemoryActivity::drawTable(toybox::Screen& screen, const fui::Rect& area, const bool reveal) {
  for (int i = 0; i < game.count; ++i) {
    const fui::Rect card = cardRect(area, i);
    if (game.taken[i] != 0 && !reveal) {
      kidsui::cardGap(screen, card);
      continue;
    }
    const bool faceUp = reveal || memory::isUp(game, i) || memory::isPeek(game, i);
    if (faceUp) {
      kidsui::cardFace(screen, card, game.face[i]);
    } else {
      kidsui::cardBack(screen, card, kidsart::Back::Circuit);
    }
    if (memory::isUp(game, i)) kidsui::cardMark(screen, card);
  }
}

void MemoryActivity::buildPlay(toybox::Screen& screen) {
  kidsui::playChrome(screen, "MATCHING PAIRS");

  char status[40];
  if (mode == kids::Mode::Device) {
    std::snprintf(status, sizeof(status), "%s", game.turn == 0 ? "YOUR TURN" : "THE DEVICE IS THINKING");
  } else if (mode == kids::Mode::Link) {
    std::snprintf(status, sizeof(status), "%s", game.turn == linkSeat() ? "YOUR TURN" : "THEIR TURN");
  } else {
    std::snprintf(status, sizeof(status), "PLAYER %d'S TURN", game.turn + 1);
  }
  bottomPill(screen, status);

  char score[64];
  std::snprintf(score, sizeof(score), "%s: %d    %s: %d", seatName(0), game.pairs[0], seatName(1), game.pairs[1]);
  kidsui::line(screen, screen.takeTop(30, toybox::kGutter), score, toybox::kUiFont);

  table = screen.body();
  drawTable(screen, table, false);
}

void MemoryActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  (void)event;
  for (int i = 0; i < game.count; ++i) {
    const fui::Rect card = cardRect(table, i);
    // A few pixels of slack round each card: small fingers land near, not on.
    if (x >= card.x - 4 && x < card.x + card.width + 4 && y >= card.y - 4 && y < card.y + card.height + 4) {
      turnOver(i);
      return;
    }
  }
}

void MemoryActivity::resultLine(char* out, const size_t size) const {
  std::snprintf(out, size, "%d PAIRS TO %d", game.pairs[0] > game.pairs[1] ? game.pairs[0] : game.pairs[1],
                game.pairs[0] > game.pairs[1] ? game.pairs[1] : game.pairs[0]);
}

void MemoryActivity::drawResult(toybox::Screen& screen, const fui::Rect& area) { drawTable(screen, area, true); }
