#include "OldMaidActivity.h"

#include <Memory.h>

#include <cstdio>

#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

const char* const kHowTo[] = {
    "THERE ARE TWO OF EVERY PICTURE, AND ONE OLD MAID. PAIRS GO DOWN BY THEMSELVES.",
    "ON YOUR TURN, TAP ONE OF THE OTHER PLAYER'S CARDS TO TAKE IT. YOU CANNOT SEE WHAT IT IS!",
    "IF IT MATCHES A CARD YOU HAVE, THE PAIR GOES DOWN. THEN IT IS THEIR TURN TO TAKE ONE OF YOURS.",
    "WHOEVER IS LEFT HOLDING THE OLD MAID AT THE END LOSES. THE LEVEL SETS HOW MANY PAIRS THERE ARE.",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "OLD MAID";
  spec.levels[0] = "6 PAIRS";
  spec.levels[1] = "9 PAIRS";
  spec.levels[2] = "12 PAIRS";
  spec.howTo = kHowTo;
  spec.howToCount = 4;
  spec.vsDevice = true;
  spec.pass = true;
  spec.nearby = true;
  spec.linkId = linkplay::GameId::OldMaid;
  spec.hidesHands = true;
  spec.levelSlot = 2;
  spec.picture = kidsui::kOldMaidCard;
  return spec;
}();

constexpr int kTheirColumns = 7;
constexpr int kMineColumns = 5;

}  // namespace

std::unique_ptr<Activity> OldMaidActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<OldMaidActivity>(renderer, mappedInput);
}

const kids::Spec& OldMaidActivity::spec() const { return kSpec; }

int OldMaidActivity::faceOf(const uint8_t card) const {
  return card == oldmaid::kMaid ? kidsui::kOldMaidCard : game.picture[card];
}

bool OldMaidActivity::autoStepDue() const {
  return mode == kids::Mode::Device && game.dealt != 0 && !oldmaid::over(game) && game.turn == 1;
}

void OldMaidActivity::autoStep() { oldmaid::take(game, rng.below(game.count[0]), rng); }

void OldMaidActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  (void)event;
  const int them = 1 - game.turn;
  const int at = kidsui::cardGridAt(theirArea, game.count[them], kTheirColumns, x, y);
  if (at < 0) return;
  if (oldmaid::take(game, at, rng)) changed();
}

void OldMaidActivity::buildPlay(toybox::Screen& screen) {
  kidsui::playChrome(screen, "OLD MAID");
  const int me = viewSeat();
  const int them = 1 - me;

  char status[48];
  if (mode == kids::Mode::Device && game.turn == 1) {
    std::snprintf(status, sizeof(status), "THE DEVICE IS CHOOSING");
  } else if (game.turn == me) {
    std::snprintf(status, sizeof(status), "TAKE ONE OF THEIR CARDS");
  } else {
    std::snprintf(status, sizeof(status), "%s TURN", mode == kids::Mode::Link ? "THEIR" : "THE OTHER PLAYER'S");
  }
  bottomPill(screen, status);

  char label[48];
  std::snprintf(label, sizeof(label), "%s: %d CARDS", seatName(them), game.count[them]);
  kidsui::line(screen, screen.takeTop(28, 4), label, toybox::kTileFont, fui::TextAlign::Left);
  theirArea = screen.takeTop(200, toybox::kGutter);
  for (int i = 0; i < game.count[them]; ++i) {
    kidsui::cardBack(screen, kidsui::cardGrid(theirArea, i, game.count[them], kTheirColumns), kidsart::Back::Maid);
  }

  // What just happened. The player whose card was taken knows which it was.
  char said[120] = "";
  if (game.lastSeat != oldmaid::kNone) {
    const int taker = game.lastSeat;
    const bool seen = taker == me || 1 - taker == me;
    const char* name = game.lastCard == oldmaid::kMaid ? "OLD MAID" : kidsart::cardLabel(game.picture[game.lastCard]);
    if (seen && taker == me) {
      std::snprintf(said, sizeof(said), "YOU TOOK %s %s%s",
                    game.lastCard == oldmaid::kMaid ? "THE" : kidsui::article(name), name,
                    game.lastPaired ? " AND MADE A PAIR!" : ".");
    } else if (seen) {
      std::snprintf(said, sizeof(said), "%s TOOK YOUR %s%s", seatName(taker), name,
                    game.lastPaired ? " AND MADE A PAIR." : ".");
    }
  } else {
    std::snprintf(said, sizeof(said), "%s GOES FIRST.", seatName(game.turn));
  }
  kidsui::line(screen, screen.takeTop(64, toybox::kGutter), said, toybox::kBodyFont, fui::TextAlign::Center, 2);

  char mine[48];
  std::snprintf(mine, sizeof(mine), "%s: %d PAIRS DOWN", seatName(me), game.pairs[me]);
  kidsui::line(screen, screen.takeBottom(28, toybox::kGutter), mine, toybox::kTileFont);

  const fui::Rect area = screen.body();
  for (int i = 0; i < game.count[me]; ++i) {
    kidsui::cardFace(screen, kidsui::cardGrid(area, i, game.count[me], kMineColumns), faceOf(game.hand[me][i]));
  }
}

void OldMaidActivity::resultLine(char* out, const size_t size) const {
  const int loser = oldmaid::holderOfMaid(game);
  std::snprintf(out, size, "%s HAD THE OLD MAID", loser < 0 ? "NOBODY" : seatName(loser));
}

void OldMaidActivity::drawResult(toybox::Screen& screen, const fui::Rect& area) {
  const int side = area.height < area.width ? area.height : area.width;
  const int w = side * 3 / 4;
  kidsui::cardFace(screen,
                   fui::makeRect(static_cast<int16_t>(area.x + (area.width - w) / 2),
                                 static_cast<int16_t>(area.y + (area.height - side) / 2), static_cast<int16_t>(w),
                                 static_cast<int16_t>(side)),
                   kidsui::kOldMaidCard);
}
