#pragma once

// The kids games' shared activity: everything about a game that is not its
// board. The menu with its LEVEL row, HOW TO PLAY, the device's turns, pass and
// play with a no-peeking screen between hidden hands, PLAY NEARBY over the link,
// the result screen and the session's record. A game supplies its rules and its
// board through the hooks below and inherits the rest, so all twelve behave
// alike.
//
// Derives from LinkActivity even for the puzzles, which never call enterLink():
// one base is simpler than two, and the link code is in the image anyway.
//
// How a turn moves between devices. The whole game state travels (it is small
// and trivially copyable, LinkPlay's rule), and it is sent when this device's
// turn ENDS, not after every tap: a Memory turn that finds a pair goes on, and
// the other device sees the state once the turn passes. Whoever goes first
// deals; the other device waits, showing WAITING, until the first state
// arrives. A game's state therefore carries a `dealt` flag, and a state that has
// not been dealt is never over.

#include <cstddef>

#include "../link/LinkActivity.h"
#include "../ui/ToyboxScreen.h"
#include "KidsCommon.h"
#include "KidsScreens.h"

namespace kids {

struct Spec {
  const char* title = "";
  // What LEVEL reads for Easy, Normal and Hard.
  const char* levels[3] = {"EASY", "NORMAL", "HARD"};
  const char* const* howTo = nullptr;
  int howToCount = 0;
  // PLAY means against the device (a two-seat game) rather than alone.
  bool vsDevice = false;
  bool pass = false;
  bool nearby = false;
  linkplay::GameId linkId = linkplay::GameId::Test;
  // Hands the other player must not see: pass and play shows a no-peeking
  // screen between turns.
  bool hidesHands = false;
  // This game's character in /.crosspoint/kids.lvl.
  int levelSlot = 0;
  // The card the menu shows, a kidsart card index (or kidsui::kOldMaidCard).
  int picture = -1;
  // The default level for a first visit.
  Level firstLevel = Level::Easy;
};

enum class Screen : uint8_t { Menu, HowTo, Play, Pass, Result };

class KidsBase : public linkplay::LinkActivity {
 public:
  KidsBase(const char* name, GfxRenderer& renderer, MappedInputManager& mappedInput)
      : linkplay::LinkActivity(name, renderer, mappedInput) {}

  void onEnter() override;

 protected:
  // --- what a game supplies -------------------------------------------------

  virtual const Spec& spec() const = 0;
  // Deal a fresh game for `mode` and `level`, drawing on `rng`.
  virtual void newGame() = 0;
  // The board. Call bottomPill() for the status capsule so pass and play can
  // put its PASS button there instead.
  virtual void buildPlay(toybox::Screen& screen) = 0;
  // A tap on the play screen, while this device may act. `event` is the
  // routed action (kidsui::ActionGame and up are the game's own) and x, y the
  // raw tap, for boards hit-tested by arithmetic.
  virtual void onPlayTap(const freeink::ui::ActionEvent& event, int x, int y) = 0;
  // Something should happen without a tap: the device's move, or a turn
  // ending. Called no sooner than autoStepDelayMs() after the last change.
  virtual bool autoStepDue() const { return false; }
  virtual void autoStep() {}
  virtual uint32_t autoStepDelayMs() const { return 1200; }
  virtual bool dealt() const { return true; }
  virtual bool over() const = 0;
  // The seat that won: 0, 1, or -1 for a tie (and for a puzzle, 0 when solved).
  virtual int winner() const = 0;
  // Whose turn it is, 0 or 1. A puzzle is always 0.
  virtual int seatToAct() const { return 0; }
  // A line under the result headline ("5 PAIRS TO 3").
  virtual void resultLine(char* out, size_t size) const {
    if (size > 0) out[0] = '\0';
  }
  // The finished board in the result screen's body.
  virtual void drawResult(toybox::Screen& screen, const freeink::ui::Rect& area) {
    (void)screen;
    (void)area;
  }
  // The headline for a solved puzzle.
  virtual const char* soloHeadline() const { return "YOU DID IT!"; }
  // A side key on the play screen.
  virtual void onSideKey(bool forward) { (void)forward; }

  // State plumbing, supplied by KidsGame<State>.
  virtual void sendState() = 0;
  virtual void clearState() = 0;

  // --- what a game gets ------------------------------------------------------

  Mode mode = Mode::Solo;
  Level level = Level::Easy;
  Rng rng;

  // Whose cards this device shows face up.
  int viewSeat() const;
  // Whether the person holding this device may act now.
  bool canAct() const;
  // Call after every change to the game: repaints, restarts the auto-step
  // clock, and sends the state when this device's turn has just ended.
  void changed();
  // The status capsule, or in pass and play when the turn has passed, the
  // PASS TO PLAYER N button.
  void bottomPill(toybox::Screen& screen, const char* status);
  // "PLAYER 1" / "YOU" / "THE DEVICE" / "THEM", for seat `seat` as this device
  // should say it.
  const char* seatName(int seat) const;
  bool passPending() const;
  int linkSeat() const { return mySeat; }

  // --- LinkActivity -----------------------------------------------------------

  const char* linkGameTitle() const override { return spec().title; }
  const char* linkHeadline() const override;
  void onMatchStart(bool goesFirst) override;
  void onRematch() override;
  void onLinkEnded() override;
  bool matchGameOver() const override { return dealt() && over(); }
  void onMatchEnded() override;
  void gameLoop() override;
  void gameRender() override;

 private:
  void goTo(Screen next);
  void begin(Mode next);
  void recordResult();
  const char* headline() const;
  void loadLevel();
  void saveLevel() const;
  void routeMenu(int row);

  Screen screen = Screen::Menu;
  int howToPage = 0;
  int menuSelected = -1;
  int mySeat = 0;
  // The seat that last took the device in pass and play.
  int shownSeat = 0;
  bool resultRecorded = false;
  unsigned long lastChangeMs = 0;
  Mode lastMode = Mode::Device;
  // The session's record, per mode, never written to the card.
  uint16_t wins[4][2] = {};
  uint16_t ties[4] = {};
  bool interactionsReady = false;
  toybox::Interactions interactions;
};

// A game over a trivially copyable State, which is what travels over the link.
template <typename State>
class KidsGame : public KidsBase {
 public:
  using KidsBase::KidsBase;

 protected:
  State game{};

  // Whether a state from the other device is believable. Reject anything that
  // could crash a board: an index past an array, a count past a deck.
  virtual bool plausible(const State& state) const = 0;

  linkplay::PlayBase& linkState() override { return play; }
  const linkplay::PlayBase& linkState() const override { return play; }

  bool takeOpponentState() override {
    State arriving{};
    if (!play.takeOpponent(arriving)) return false;
    if (!plausible(arriving)) return false;
    game = arriving;
    return true;
  }

  void sendState() override { play.play(game); }
  void clearState() override { game = State{}; }

 private:
  linkplay::Play<State> play;
};

// A puzzle: one player, no link. Its state can be any size; only a tiny
// placeholder sits behind the link layer it never starts.
struct NoLink {
  uint8_t unused = 0;
};

template <typename State>
class KidsSolo : public KidsBase {
 public:
  using KidsBase::KidsBase;

 protected:
  State game{};

  linkplay::PlayBase& linkState() override { return play; }
  const linkplay::PlayBase& linkState() const override { return play; }
  bool takeOpponentState() override { return false; }
  void sendState() override {}
  void clearState() override { game = State{}; }

 private:
  linkplay::Play<NoLink> play;
};

}  // namespace kids
