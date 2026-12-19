#include "GoFishActivity.h"

#include <Memory.h>

#include <cstdio>

#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

const char* const kHowTo[] = {
    "THERE ARE FOUR OF EVERY PICTURE. ANY TWO THE SAME ARE A PAIR, AND GO DOWN BY THEMSELVES.",
    "ON YOUR TURN, TAP ONE OF YOUR CARDS TO ASK FOR ITS PICTURE. IF THE OTHER PLAYER HAS ONE, YOU GET IT AND GO AGAIN.",
    "IF THEY DO NOT, GO FISH! YOU TAKE A CARD FROM THE POND. IF IT IS THE ONE YOU ASKED FOR, YOU GO AGAIN.",
    "WHEN ALL THE PAIRS ARE DOWN, WHOEVER HAS THE MOST WINS. THE LEVEL SETS HOW MUCH THE DEVICE REMEMBERS.",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "GO FISH";
  spec.howTo = kHowTo;
  spec.howToCount = 4;
  spec.vsDevice = true;
  spec.pass = true;
  spec.nearby = true;
  spec.linkId = linkplay::GameId::GoFish;
  spec.hidesHands = true;
  spec.levelSlot = 1;
  spec.picture = 2;  // the fish
  return spec;
}();

constexpr int kHandColumns = 5;

}  // namespace

std::unique_ptr<Activity> GoFishActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<GoFishActivity>(renderer, mappedInput);
}

const kids::Spec& GoFishActivity::spec() const { return kSpec; }

void GoFishActivity::newGame() {
  gofish::deal(game, rng);
  brain.reset();
}

int GoFishActivity::hand(const int seat, int* ranks) const {
  int n = 0;
  for (int r = 0; r < gofish::kRanks; ++r) {
    if (game.have[seat][r] != 0) ranks[n++] = r;
  }
  return n;
}

bool GoFishActivity::autoStepDue() const {
  return mode == kids::Mode::Device && game.dealt != 0 && !gofish::over(game) && game.turn == 1;
}

void GoFishActivity::autoStep() {
  const int rank = brain.choose(game, 1, level, rng);
  if (rank < 0) return;
  if (gofish::ask(game, rank)) brain.watch(game, 1, level, rng);
}

void GoFishActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  (void)event;
  int ranks[gofish::kRanks];
  const int n = hand(viewSeat(), ranks);
  const int at = kidsui::cardGridAt(handArea, n, kHandColumns, x, y);
  if (at < 0) return;
  if (!gofish::ask(game, ranks[at])) return;
  if (mode == kids::Mode::Device) brain.watch(game, 1, level, rng);
  changed();
}

void GoFishActivity::message(char* out, const size_t size) const {
  if (game.lastRank == gofish::kNone) {
    std::snprintf(out, size, "%s GOES FIRST.", seatName(game.turn));
    return;
  }
  const int asker = game.lastSeat;
  const char* who = seatName(asker);
  const char* other = seatName(1 - asker);
  const char* wanted = kidsart::cardLabel(game.picture[game.lastRank]);
  const char* a = kidsui::article(wanted);
  const bool mine = viewSeat() == asker;
  const char* drawn = game.lastDrawn == gofish::kNone ? "" : kidsart::cardLabel(game.picture[game.lastDrawn]);
  switch (static_cast<gofish::What>(game.lastWhat)) {
    case gofish::What::Gave:
      std::snprintf(out, size, "%s ASKED FOR %s %s. %s HAD ONE!", who, a, wanted, other);
      return;
    case gofish::What::Lucky:
      std::snprintf(out, size, "%s ASKED FOR %s %s. GO FISH! %s FISHED UP %s %s. GO AGAIN!", who, a, wanted, who, a,
                    wanted);
      return;
    case gofish::What::GoFish:
      if (mine) {
        std::snprintf(out, size, "%s ASKED FOR %s %s. GO FISH! YOU DREW %s %s.", who, a, wanted, kidsui::article(drawn),
                      drawn);
      } else {
        std::snprintf(out, size, "%s ASKED FOR %s %s. GO FISH!", who, a, wanted);
      }
      return;
    case gofish::What::EmptyPond:
      std::snprintf(out, size, "%s ASKED FOR %s %s. THE POND IS EMPTY!", who, a, wanted);
      return;
    case gofish::What::Nothing:
      break;
  }
  out[0] = '\0';
}

void GoFishActivity::buildPlay(toybox::Screen& screen) {
  char right[24];
  std::snprintf(right, sizeof(right), "POND %d", gofish::pondLeft(game));
  kidsui::playChrome(screen, "GO FISH", right);

  const int me = viewSeat();
  const int them = 1 - me;
  char status[48];
  if (mode == kids::Mode::Device && game.turn == 1) {
    std::snprintf(status, sizeof(status), "THE DEVICE IS THINKING");
  } else if (game.turn == me) {
    std::snprintf(status, sizeof(status), "TAP A CARD TO ASK FOR IT");
  } else {
    std::snprintf(status, sizeof(status), "%s TURN", mode == kids::Mode::Link ? "THEIR" : "THE OTHER PLAYER'S");
  }
  bottomPill(screen, status);

  // The other player: their cards face down, and the pairs both have made.
  const fui::Rect top = screen.takeTop(96, toybox::kGutter);
  const int theirs = gofish::handSize(game, them);
  for (int i = 0; i < theirs && i < 10; ++i) {
    kidsui::cardBack(screen, fui::makeRect(static_cast<int16_t>(top.x + i * 26), top.y, 60, 84), kidsart::Back::Fish);
  }
  char pairs[80];
  std::snprintf(pairs, sizeof(pairs), "%s: %d PAIRS", seatName(them), game.pairs[them]);
  kidsui::line(screen,
               fui::makeRect(static_cast<int16_t>(top.x + 300), top.y, static_cast<int16_t>(top.width - 300), 84),
               pairs, toybox::kTileFont, fui::TextAlign::Right, 3);

  char said[200];
  message(said, sizeof(said));
  kidsui::line(screen, screen.takeTop(96, toybox::kGutter), said, toybox::kBodyFont, fui::TextAlign::Center, 3);

  char mine[48];
  std::snprintf(mine, sizeof(mine), "%s: %d PAIRS", seatName(me), game.pairs[me]);
  kidsui::line(screen, screen.takeBottom(30, toybox::kGutter), mine, toybox::kUiFont);

  handArea = screen.body();
  // In pass and play the hand on show is the one whose turn it was until the
  // device has changed hands; passPending() covers it up meanwhile.
  int ranks[gofish::kRanks];
  const int n = hand(me, ranks);
  for (int i = 0; i < n; ++i) {
    kidsui::cardFace(screen, kidsui::cardGrid(handArea, i, n, kHandColumns), game.picture[ranks[i]]);
  }
  if (n == 0) {
    kidsui::line(screen, handArea, "NO CARDS LEFT", toybox::kUiFont);
  }
}

void GoFishActivity::resultLine(char* out, const size_t size) const {
  const int hi = game.pairs[0] > game.pairs[1] ? game.pairs[0] : game.pairs[1];
  const int lo = game.pairs[0] > game.pairs[1] ? game.pairs[1] : game.pairs[0];
  std::snprintf(out, size, "%d PAIRS TO %d", hi, lo);
}
