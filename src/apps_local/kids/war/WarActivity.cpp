#include "WarActivity.h"

#include <Memory.h>

#include <cstdio>

#include "../../ui/Toybox.h"
#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

const char* const kHowTo[] = {
    "EVERY CARD HAS A NUMBER, AND THAT MANY SPOTS TO COUNT.",
    "TAP TO TURN OVER YOUR TOP CARD. THE BIGGER NUMBER WINS, AND TAKES BOTH CARDS.",
    "THE SAME NUMBER IS A WAR! EACH PLAYER PUTS ONE CARD FACE DOWN AND ONE FACE UP, AND THE BIGGER ONE TAKES THEM ALL.",
    "WHOEVER GETS ALL THE CARDS WINS, OR WHOEVER HAS MORE WHEN TIME IS UP. THE LEVEL SETS HOW LONG A GAME IS.",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "WAR";
  spec.levels[0] = "SHORT";
  spec.levels[1] = "MEDIUM";
  spec.levels[2] = "LONG";
  spec.howTo = kHowTo;
  spec.howToCount = 4;
  spec.vsDevice = true;
  spec.pass = true;
  spec.nearby = true;
  spec.linkId = linkplay::GameId::War;
  spec.levelSlot = 3;
  spec.picture = 6;  // the lion
  return spec;
}();

constexpr fui::ActionId kActionFlip = kidsui::ActionGame;

}  // namespace

std::unique_ptr<Activity> WarActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<WarActivity>(renderer, mappedInput);
}

const kids::Spec& WarActivity::spec() const { return kSpec; }

bool WarActivity::autoStepDue() const {
  // Against the device its card follows yours at once: one tap, one battle.
  return mode == kids::Mode::Device && game.dealt != 0 && !war::over(game) && game.turn == 1;
}

void WarActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  (void)x;
  (void)y;
  // Anywhere on the table turns the card; the button says so.
  if (event.action != kActionFlip) return;
  if (war::flip(game)) changed();
}

void WarActivity::drawNumberCard(toybox::Screen& screen, const fui::Rect& rect, const int value) {
  const fui::Paint ink = fui::Paint::solid(fui::Color::Black);
  screen.target().fill(rect, fui::Paint::solid(fui::Color::White));
  screen.target().stroke(rect, ink, 3);
  char number[12];
  std::snprintf(number, sizeof(number), "%d", value);
  kidsui::line(screen, fui::makeRect(rect.x, static_cast<int16_t>(rect.y + 8), rect.width, 64), number,
               toybox::kDisplayFont);
  // The spots, in rows of up to four, like a domino you can count.
  const int across = value <= 4 ? value : (value <= 6 ? 3 : 4);
  const int rows = (value + across - 1) / across;
  const int r = rect.width / 14;
  const int stepX = rect.width / (across + 1);
  const int areaTop = rect.y + 80;
  const int areaH = rect.height - 92;
  const int stepY = rows > 0 ? areaH / (rows + 1) : 0;
  for (int i = 0; i < value; ++i) {
    const int row = i / across;
    const int inRow = row == rows - 1 ? value - row * across : across;
    const int col = i % across;
    const int offset = (across - inRow) * stepX / 2;
    toybox::disc(screen, static_cast<int16_t>(rect.x + offset + (col + 1) * stepX),
                 static_cast<int16_t>(areaTop + (row + 1) * stepY), static_cast<int16_t>(r), fui::Color::Black);
  }
}

void WarActivity::buildPlay(toybox::Screen& screen) {
  char right[32];
  std::snprintf(right, sizeof(right), "TURN %d/%d", game.battles + 1, game.battleCap);
  kidsui::playChrome(screen, "WAR", right);

  const bool myTurn = canAct();
  if (myTurn) {
    kidsui::actionPill(screen, game.atWar ? "IT'S A WAR! TAP TO PLAY" : "TAP TO TURN YOUR CARD", kActionFlip);
  } else {
    char status[40];
    std::snprintf(status, sizeof(status), "%s TURN", mode == kids::Mode::Link ? "THEIR" : "THE OTHER PLAYER'S");
    kidsui::statusPill(screen, status);
  }

  // Seat 1 across the top, seat 0 at the bottom; in a match this device is
  // always at the bottom.
  const int me = mode == kids::Mode::Link ? linkSeat() : 0;
  const fui::Rect body = screen.body();
  const int half = body.height / 2;
  for (int k = 0; k < 2; ++k) {
    const int seat = k == 0 ? 1 - me : me;
    const fui::Rect band =
        fui::makeRect(body.x, static_cast<int16_t>(body.y + k * half), body.width, static_cast<int16_t>(half - 8));
    char label[40];
    std::snprintf(label, sizeof(label), "%s: %d CARDS", seatName(seat), war::total(game, seat));
    kidsui::line(screen, fui::makeRect(band.x, band.y, band.width, 26), label, toybox::kTileFont, fui::TextAlign::Left);
    const int cardH = band.height - 34;
    const int cardW = cardH * 3 / 4;
    const int y = band.y + 30;
    // The pile, face down, on the left; the card in play on the right.
    if (game.count[seat] > 0) {
      kidsui::cardBack(
          screen,
          fui::makeRect(band.x, static_cast<int16_t>(y), static_cast<int16_t>(cardW), static_cast<int16_t>(cardH)),
          kidsart::Back::Fish);
    }
    const int face = game.tableCount[seat] > 0 ? war::faceUp(game, seat) : game.shown[seat];
    const fui::Rect play = fui::makeRect(static_cast<int16_t>(band.x + band.width - cardW), static_cast<int16_t>(y),
                                         static_cast<int16_t>(cardW), static_cast<int16_t>(cardH));
    if (face > 0) {
      drawNumberCard(screen, play, face);
      if (game.lastResult == static_cast<uint8_t>(war::Result::Took) && game.lastWinner == seat &&
          game.tableCount[0] == 0) {
        kidsui::cardMark(screen, play);
      }
    }
    if (game.tableCount[seat] > 1) {
      char under[24];
      std::snprintf(under, sizeof(under), "+%d DOWN", game.tableCount[seat] - 1);
      kidsui::line(screen,
                   fui::makeRect(static_cast<int16_t>(band.x + cardW + 10), static_cast<int16_t>(y + cardH / 2 - 14),
                                 static_cast<int16_t>(band.width - cardW * 2 - 20), 28),
                   under, toybox::kUiFont);
    }
  }

  // The news, across the middle.
  char said[64] = "";
  if (game.lastResult == static_cast<uint8_t>(war::Result::War)) {
    std::snprintf(said, sizeof(said), "THE SAME! IT'S A WAR!");
  } else if (game.lastResult == static_cast<uint8_t>(war::Result::Took) && game.lastWinner != war::kNone) {
    std::snprintf(said, sizeof(said), "%s %s %d CARDS", seatName(game.lastWinner),
                  game.lastWinner == me && mode != kids::Mode::Pass ? "TAKE" : "TAKES", game.lastTaken);
  }
  if (said[0] != '\0') {
    kidsui::line(screen, fui::makeRect(body.x, static_cast<int16_t>(body.y + half - 22), body.width, 30), said,
                 toybox::kUiFont);
  }
  if (myTurn) screen.frame().hit(body, kActionFlip, 0);
}

void WarActivity::resultLine(char* out, const size_t size) const {
  std::snprintf(out, size, "%d CARDS TO %d",
                war::total(game, 0) > war::total(game, 1) ? war::total(game, 0) : war::total(game, 1),
                war::total(game, 0) > war::total(game, 1) ? war::total(game, 1) : war::total(game, 0));
}
