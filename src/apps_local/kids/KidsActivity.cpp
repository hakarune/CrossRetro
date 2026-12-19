#include "KidsActivity.h"

#include <HalStorage.h>
#include <esp_random.h>

#include <cstdio>
#include <cstring>

#include "../Shelf.h"
#include "../ui/Toybox.h"
#include "../ui/ToyboxFonts.h"
#include "../ui/ToyboxTheme.h"

namespace kids {

namespace fui = freeink::ui;

namespace {

// One character per game, the level's digit. One small file rather than
// twelve: these games share everything else too.
constexpr const char* kLevelPath = "/.crosspoint/kids.lvl";
constexpr int kLevelSlots = 16;

int modeIndex(const Mode mode) { return static_cast<int>(mode); }

}  // namespace

void KidsBase::onEnter() {
  Activity::onEnter();
  toybox::ensureFonts(renderer);
  rng.seed(esp_random());
  level = spec().firstLevel;
  loadLevel();
  mode = spec().vsDevice ? Mode::Device : Mode::Solo;
  lastMode = mode;
  screen = Screen::Menu;
  menuSelected = -1;
  requestUpdate();
}

// --- turns -------------------------------------------------------------------

int KidsBase::viewSeat() const {
  switch (mode) {
    case Mode::Link:
      return mySeat;
    case Mode::Pass:
      return shownSeat;
    case Mode::Solo:
    case Mode::Device:
      break;
  }
  return 0;
}

bool KidsBase::passPending() const {
  return mode == Mode::Pass && spec().hidesHands && dealt() && !over() && seatToAct() != shownSeat;
}

bool KidsBase::canAct() const {
  if (!dealt() || over()) return false;
  switch (mode) {
    case Mode::Solo:
      return true;
    case Mode::Device:
      return seatToAct() == 0;
    case Mode::Pass:
      return !passPending();
    case Mode::Link:
      return linkYourTurn() && seatToAct() == mySeat;
  }
  return false;
}

void KidsBase::changed() {
  lastChangeMs = millis();
  if (mode == Mode::Link && inMatch() && linkYourTurn() && (over() || seatToAct() != mySeat)) sendState();
  // A pass and play game whose hands are open (no no-peeking screen) simply
  // follows the turn.
  if (mode == Mode::Pass && !spec().hidesHands) shownSeat = seatToAct();
  requestUpdate();
}

void KidsBase::bottomPill(toybox::Screen& screen, const char* status) {
  if (passPending()) {
    char label[32];
    std::snprintf(label, sizeof(label), "PASS TO PLAYER %d", seatToAct() + 1);
    // The label is copied by the button into the frame before this returns.
    kidsui::actionPill(screen, label, kidsui::ActionReady, 1);
    return;
  }
  kidsui::statusPill(screen, status);
}

const char* KidsBase::seatName(const int seat) const {
  switch (mode) {
    case Mode::Device:
      return seat == 0 ? "YOU" : "THE DEVICE";
    case Mode::Pass:
      return seat == 0 ? "PLAYER 1" : "PLAYER 2";
    case Mode::Link:
      return seat == mySeat ? "YOU" : "THEM";
    case Mode::Solo:
      break;
  }
  return "YOU";
}

// --- flow --------------------------------------------------------------------

void KidsBase::goTo(const Screen next) {
  screen = next;
  requestUpdate();
}

void KidsBase::begin(const Mode next) {
  mode = next;
  lastMode = next;
  mySeat = 0;
  shownSeat = 0;
  resultRecorded = false;
  newGame();
  lastChangeMs = millis();
  goTo(Screen::Play);
}

void KidsBase::recordResult() {
  if (resultRecorded) return;
  resultRecorded = true;
  const int who = winner();
  if (who < 0) {
    ++ties[modeIndex(mode)];
    return;
  }
  // From this device's chair: seat 0 is "you" except in a match, where you are
  // whichever seat the coin gave you.
  const int seat = mode == Mode::Link ? (who == mySeat ? 0 : 1) : who;
  ++wins[modeIndex(mode)][seat];
}

const char* KidsBase::headline() const {
  const int who = winner();
  switch (mode) {
    case Mode::Solo:
      return soloHeadline();
    case Mode::Device:
      if (who < 0) return "A TIE!";
      return who == 0 ? "YOU WIN!" : "THE DEVICE WINS";
    case Mode::Pass:
      if (who < 0) return "A TIE!";
      return who == 0 ? "PLAYER 1 WINS!" : "PLAYER 2 WINS!";
    case Mode::Link:
      if (who < 0) return "A TIE!";
      return who == mySeat ? "YOU WIN!" : "THEY WIN";
  }
  return "";
}

void KidsBase::loadLevel() {
  if (!Storage.exists(kLevelPath)) return;
  char buffer[kLevelSlots + 2] = {};
  if (Storage.readFileToBuffer(kLevelPath, buffer, sizeof(buffer)) == 0) return;
  const int slot = spec().levelSlot;
  if (slot < 0 || slot >= kLevelSlots) return;
  const int value = buffer[slot] - '0';
  if (value >= 0 && value < static_cast<int>(Level::Count_)) level = static_cast<Level>(value);
}

void KidsBase::saveLevel() const {
  char buffer[kLevelSlots + 2] = {};
  if (Storage.exists(kLevelPath)) Storage.readFileToBuffer(kLevelPath, buffer, sizeof(buffer));
  for (int i = 0; i < kLevelSlots; ++i) {
    if (buffer[i] < '0' || buffer[i] > '9') buffer[i] = '-';
  }
  const int slot = spec().levelSlot;
  if (slot < 0 || slot >= kLevelSlots) return;
  buffer[slot] = static_cast<char>('0' + levelIndex(level));
  buffer[kLevelSlots] = '\n';
  buffer[kLevelSlots + 1] = '\0';
  Storage.writeFile(kLevelPath, String(buffer));
}

void KidsBase::routeMenu(const int row) {
  menuSelected = -1;
  switch (static_cast<kidsui::MenuRow>(row)) {
    case kidsui::MenuRow::Play:
      begin(spec().vsDevice ? Mode::Device : Mode::Solo);
      return;
    case kidsui::MenuRow::Level: {
      level = nextLevel(level);
      saveLevel();
      // Keep the highlight on LEVEL, which is where the finger is.
      kidsui::MenuModel model;
      model.pass = spec().pass;
      model.nearby = spec().nearby;
      kidsui::MenuRow rows[static_cast<int>(kidsui::MenuRow::Count)];
      const int count = kidsui::menuRows(model, rows);
      for (int i = 0; i < count; ++i) {
        if (rows[i] == kidsui::MenuRow::Level) menuSelected = i;
      }
      requestUpdate();
      return;
    }
    case kidsui::MenuRow::Pass:
      begin(Mode::Pass);
      return;
    case kidsui::MenuRow::Nearby:
      enterLink(spec().linkId);
      return;
    case kidsui::MenuRow::HowTo:
      howToPage = 0;
      goTo(Screen::HowTo);
      return;
    case kidsui::MenuRow::Count:
      return;
  }
}

// --- link --------------------------------------------------------------------

const char* KidsBase::linkHeadline() const {
  if (linkPhase() == linkplay::PlayBase::Phase::Searching) return "LOOKING FOR A PLAYER";
  if (dealt() && over()) return headline();
  return spec().title;
}

void KidsBase::onMatchStart(const bool goesFirst) {
  mode = Mode::Link;
  lastMode = Mode::Link;
  mySeat = goesFirst ? 0 : 1;
  resultRecorded = false;
  // Whoever goes first deals; the other waits for the deal to arrive with the
  // first move. A cleared state is not dealt, and an undealt state is never
  // over, so the waiting device cannot announce a winner.
  if (goesFirst) {
    newGame();
  } else {
    clearState();
  }
  lastChangeMs = millis();
  goTo(Screen::Play);
}

void KidsBase::onRematch() { onMatchStart(mySeat == 0); }

void KidsBase::onLinkEnded() {
  mode = spec().vsDevice ? Mode::Device : Mode::Solo;
  mySeat = 0;
  goTo(Screen::Menu);
}

void KidsBase::onMatchEnded() {
  recordResult();
  goTo(Screen::Result);
}

// --- loop ----------------------------------------------------------------------

void KidsBase::gameLoop() {
  if (mappedInput.wasReleased(MappedInputManager::Button::Back)) {
    if (inMatch()) {
      leaveLink();
      return;
    }
    if (screen == Screen::Menu) {
      shelf::leave(renderer, mappedInput);
      return;
    }
    goTo(Screen::Menu);
    return;
  }

  const bool forward = mappedInput.wasReleased(MappedInputManager::Button::Down);
  const bool backward = mappedInput.wasReleased(MappedInputManager::Button::Up);
  if (forward || backward) {
    if (screen == Screen::HowTo && spec().howToCount > 0) {
      const int pages = spec().howToCount;
      howToPage = (howToPage + (forward ? 1 : pages - 1)) % pages;
      requestUpdate();
      return;
    }
    if (screen == Screen::Play && canAct()) {
      onSideKey(forward);
      return;
    }
  }

  if (screen == Screen::Play) {
    if (mode == Mode::Link && inMatch() && !linkYourTurn()) {
      if (takeOpponentState()) {
        lastChangeMs = millis();
        requestUpdate();
      }
      return;
    }
    if (dealt() && over()) {
      // A match ends through onMatchEnded(), on both devices together.
      if (mode != Mode::Link) {
        recordResult();
        goTo(Screen::Result);
      }
      return;
    }
    if (autoStepDue() && millis() - lastChangeMs >= autoStepDelayMs()) {
      autoStep();
      changed();
      return;
    }
  }

  int tapX = 0;
  int tapY = 0;
  fui::InputSnapshot input;
  if (mappedInput.wasScreenTapped(tapX, tapY)) {
    input.touchReleased = true;
    input.touchX = static_cast<int16_t>(tapX);
    input.touchY = static_cast<int16_t>(tapY);
  }
  if (!input.touchReleased || !interactionsReady) return;
  const fui::ActionEvent event = interactions.route(input);

  switch (screen) {
    case Screen::Menu:
      if (event.action == kidsui::ActionMenuRow) routeMenu(event.value);
      return;
    case Screen::HowTo:
      if (event.action != kidsui::ActionHowToNext) return;
      if (howToPage + 1 < spec().howToCount) {
        ++howToPage;
        requestUpdate();
        return;
      }
      goTo(Screen::Menu);
      return;
    case Screen::Pass:
      if (event.action == kidsui::ActionReady) {
        shownSeat = seatToAct();
        goTo(Screen::Play);
      }
      return;
    case Screen::Result:
      if (event.action == kidsui::ActionAgain) {
        if (mode == Mode::Link && inMatch()) {
          proposeRematch();
          return;
        }
        begin(mode);
        return;
      }
      if (event.action == kidsui::ActionDone) {
        if (mode == Mode::Link && inMatch()) {
          leaveLink();
          return;
        }
        goTo(Screen::Menu);
      }
      return;
    case Screen::Play:
      if (event.action == kidsui::ActionReady && event.value == 1 && passPending()) {
        goTo(Screen::Pass);
        return;
      }
      if (!canAct()) return;
      onPlayTap(event, tapX, tapY);
      return;
  }
}

// --- render --------------------------------------------------------------------

void KidsBase::gameRender() {
  renderer.clearScreen();
  fui::GfxRendererTarget target = toybox::makeTarget(renderer);
  const fui::DeviceContext device = target.deviceContext();
  const fui::InputSnapshot noInput{};
  interactionsReady = false;
  toybox::Frame frame(target, device, noInput, interactions);
  toybox::Screen surface(frame);
  const Spec& game = spec();

  switch (screen) {
    case Screen::Menu: {
      char record[64] = "";
      const int m = modeIndex(lastMode);
      const int played = wins[m][0] + wins[m][1] + ties[m];
      if (played > 0) {
        switch (lastMode) {
          case Mode::Solo:
            std::snprintf(record, sizeof(record), "SOLVED %d", static_cast<int>(wins[m][0]));
            break;
          case Mode::Device:
            std::snprintf(record, sizeof(record), "YOU %d    DEVICE %d", static_cast<int>(wins[m][0]),
                          static_cast<int>(wins[m][1]));
            break;
          case Mode::Pass:
            std::snprintf(record, sizeof(record), "PLAYER 1: %d    PLAYER 2: %d", static_cast<int>(wins[m][0]),
                          static_cast<int>(wins[m][1]));
            break;
          case Mode::Link:
            std::snprintf(record, sizeof(record), "YOU %d    THEM %d", static_cast<int>(wins[m][0]),
                          static_cast<int>(wins[m][1]));
            break;
        }
      }
      kidsui::MenuModel model;
      model.title = game.title;
      model.playSubtitle = game.vsDevice ? "AGAINST THE DEVICE" : nullptr;
      model.levelLabel = game.levels[levelIndex(level)];
      model.pass = game.pass;
      model.nearby = game.nearby;
      model.record = record;
      model.selected = menuSelected;
      model.picture = game.picture;
      kidsui::buildMenu(surface, model);
      break;
    }
    case Screen::HowTo: {
      kidsui::HowToModel model;
      model.pages = game.howTo;
      model.count = game.howToCount;
      model.page = howToPage;
      kidsui::buildHowTo(surface, "HOW TO PLAY", model);
      break;
    }
    case Screen::Pass: {
      kidsui::PassModel model;
      model.title = game.title;
      model.who = seatToAct() == 0 ? "PLAYER 1" : "PLAYER 2";
      kidsui::buildPass(surface, model);
      break;
    }
    case Screen::Play: {
      if (!dealt()) {
        kidsui::playChrome(surface, game.title);
        kidsui::statusPill(surface, "WAITING");
        const fui::Rect body = surface.body();
        char waiting[64];
        std::snprintf(waiting, sizeof(waiting), "WAITING FOR %s TO START", opponentName());
        kidsui::line(surface, fui::makeRect(body.x, static_cast<int16_t>(body.y + body.height / 3), body.width, 90),
                     waiting, toybox::kBodyFont, fui::TextAlign::Center, 3);
        break;
      }
      buildPlay(surface);
      break;
    }
    case Screen::Result: {
      char line[64];
      resultLine(line, sizeof(line));
      kidsui::ResultModel model;
      model.headline = headline();
      model.line = line;
      const fui::Rect area = kidsui::buildResult(surface, model);
      drawResult(surface, area);
      break;
    }
  }

  interactionsReady = true;
  toybox::reportOverflow(interactions, game.title);

  const auto labels = mappedInput.mapLabels("Back", "", "", "");
  GUI.drawButtonHints(renderer, labels.btn1, labels.btn2, labels.btn3, labels.btn4);
  renderer.displayBuffer();
}

}  // namespace kids
