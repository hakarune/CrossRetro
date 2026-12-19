#include "NimActivity.h"

#include <Memory.h>

#include <cstdio>

#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

const char* const kHowTo[] = {
    "ON YOUR TURN, TAKE AS MANY APPLES AS YOU LIKE, BUT ONLY FROM ONE ROW.",
    "TAP AN APPLE TO TAKE IT AND EVERY APPLE TO ITS RIGHT IN THAT ROW.",
    "WHOEVER TAKES THE VERY LAST APPLE WINS!",
    "THERE IS A SECRET WAY TO ALWAYS WIN. ON HARD THE DEVICE KNOWS IT. CAN YOU FIND IT TOO?",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "NIM";
  spec.howTo = kHowTo;
  spec.howToCount = 4;
  spec.vsDevice = true;
  spec.pass = true;
  spec.nearby = true;
  spec.linkId = linkplay::GameId::Nim;
  spec.levelSlot = 6;
  spec.picture = 28;  // the apple
  return spec;
}();

}  // namespace

std::unique_ptr<Activity> NimActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<NimActivity>(renderer, mappedInput);
}

const kids::Spec& NimActivity::spec() const { return kSpec; }

void NimActivity::newGame() { nim::deal(game, level, rng); }

bool NimActivity::autoStepDue() const {
  return mode == kids::Mode::Device && game.dealt != 0 && !nim::over(game) && game.turn == 1;
}

void NimActivity::autoStep() {
  const nim::Move move = nim::choose(game, level, rng);
  nim::take(game, move.row, move.n);
}

fui::Rect NimActivity::appleRect(const fui::Rect& area, const int row, const int i) const {
  const int rows = game.rows < 1 ? 1 : game.rows;
  const int rowH = area.height / rows;
  int side = area.width / nim::kMaxPerRow - 6;
  if (side > rowH - 12) side = rowH - 12;
  const int left = area.x + (area.width - nim::kMaxPerRow * (side + 6)) / 2;
  return fui::makeRect(static_cast<int16_t>(left + i * (side + 6)),
                       static_cast<int16_t>(area.y + row * rowH + (rowH - side) / 2), static_cast<int16_t>(side),
                       static_cast<int16_t>(side));
}

void NimActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  (void)event;
  for (int r = 0; r < game.rows; ++r) {
    for (int i = 0; i < game.count[r]; ++i) {
      const fui::Rect apple = appleRect(rowsArea, r, i);
      if (x >= apple.x - 3 && x < apple.x + apple.width + 3 && y >= apple.y - 6 && y < apple.y + apple.height + 6) {
        if (nim::take(game, r, game.count[r] - i)) changed();
        return;
      }
    }
  }
}

void NimActivity::buildPlay(toybox::Screen& screen) {
  kidsui::playChrome(screen, "NIM");
  char status[40];
  if (mode == kids::Mode::Device && game.turn == 1) {
    std::snprintf(status, sizeof(status), "THE DEVICE IS THINKING");
  } else if (mode == kids::Mode::Link) {
    std::snprintf(status, sizeof(status), "%s", game.turn == linkSeat() ? "YOUR TURN" : "THEIR TURN");
  } else if (mode == kids::Mode::Pass) {
    std::snprintf(status, sizeof(status), "PLAYER %d'S TURN", game.turn + 1);
  } else {
    std::snprintf(status, sizeof(status), "YOUR TURN");
  }
  bottomPill(screen, status);

  char said[64];
  if (game.lastSeat > 1) {
    std::snprintf(said, sizeof(said), "%d APPLES LEFT", nim::left(game));
  } else {
    std::snprintf(said, sizeof(said), "%s TOOK %d FROM ROW %d. %d LEFT.", seatName(game.lastSeat), game.lastTaken,
                  game.lastRow + 1, nim::left(game));
  }
  kidsui::line(screen, screen.takeTop(34, toybox::kGutter), said, toybox::kUiFont);

  rowsArea = screen.body();
  const fui::Paint ink = fui::Paint::solid(fui::Color::Black);
  for (int r = 0; r < game.rows; ++r) {
    for (int i = 0; i < nim::kMaxPerRow; ++i) {
      const fui::Rect apple = appleRect(rowsArea, r, i);
      if (i < game.count[r]) {
        kidsui::picture(screen, apple, kidsart::cardBits(game.picture), kidsart::kCardSide, kidsart::kCardSide);
      } else if (i == 0 || i < game.count[r] + 1) {
        // Where the row ends: a short rule, so an empty row is still a row.
        screen.target().fill(fui::makeRect(apple.x, static_cast<int16_t>(apple.y + apple.height / 2), 12, 3), ink);
      }
    }
  }
}

void NimActivity::resultLine(char* out, const size_t size) const {
  std::snprintf(out, size, "%s TOOK THE LAST APPLE", seatName(nim::winner(game) < 0 ? 0 : nim::winner(game)));
}
