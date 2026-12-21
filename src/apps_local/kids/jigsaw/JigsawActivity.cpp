#include "JigsawActivity.h"

#include <Bitmap.h>
#include <FsHelpers.h>
#include <HalStorage.h>
#include <Logging.h>
#include <Memory.h>

#include <cstdio>
#include <cstring>

#include "../../ui/ToyboxTheme.h"

namespace fui = freeink::ui;

namespace {

constexpr char kTag[] = "JIG";
constexpr char kPuzzlesDir[] = "/puzzles";
constexpr char kSleepDir[] = "/sleep";
// The tray: two rows of pieces under the board.
constexpr int16_t kTrayHeight = 220;

enum : fui::ActionId {
  ActionPrevious = kidsui::ActionGame,
  ActionNext,
  ActionUse,
  ActionMore,
};

const char* const kHowTo[] = {
    "FIRST PICK A PICTURE. PUT YOUR OWN BMP PICTURES IN A FOLDER CALLED PUZZLES ON THE CARD, OR USE THE WALLPAPERS.",
    "THE PICTURE IS CUT INTO JIGSAW PIECES. TAP A PIECE AT THE BOTTOM, THEN TAP WHERE IT GOES IN THE PICTURE.",
    "A PIECE ONLY FITS IN ITS OWN PLACE. MORE PIECES SHOWS THE REST WHEN THEY DO NOT ALL FIT AT THE BOTTOM.",
};

const kids::Spec kSpec = [] {
  kids::Spec spec;
  spec.title = "JIGSAW";
  spec.levels[0] = "6 PIECES";
  spec.levels[1] = "12 PIECES";
  spec.levels[2] = "24 PIECES";
  spec.howTo = kHowTo;
  spec.howToCount = 3;
  spec.levelSlot = 10;
  spec.picture = 9;  // the monkey
  return spec;
}();

enum class Texel : uint8_t { Clear, White, Black };

// Paints a w by h region at (sx, sy) a band of rows at a time, asking
// `texel(x, y)` for each pixel. Clear leaves the screen as it was, so a
// piece's tabs can sit over whatever is round it.
template <typename F>
void paint(toybox::Screen& screen, const int sx, const int sy, const int w, const int h, F&& texel) {
  constexpr int kBand = 16;
  constexpr int kStride = jigsaw::strideFor(jigsaw::kMaxWidth);
  static uint8_t mask[kBand * kStride];
  static uint8_t ink[kBand * kStride];
  if (w < 1 || h < 1 || w > jigsaw::kMaxWidth) return;
  const int stride = jigsaw::strideFor(w);
  for (int y0 = 0; y0 < h; y0 += kBand) {
    const int rows = h - y0 < kBand ? h - y0 : kBand;
    std::memset(mask, 0, sizeof(mask));
    std::memset(ink, 0, sizeof(ink));
    bool anyMask = false;
    bool anyInk = false;
    for (int y = 0; y < rows; ++y) {
      for (int x = 0; x < w; ++x) {
        const Texel t = texel(x, y0 + y);
        if (t == Texel::Clear) continue;
        const uint8_t bit = static_cast<uint8_t>(0x80 >> (x & 7));
        mask[y * stride + (x >> 3)] |= bit;
        anyMask = true;
        if (t == Texel::Black) {
          ink[y * stride + (x >> 3)] |= bit;
          anyInk = true;
        }
      }
    }
    const fui::Rect rect = fui::makeRect(static_cast<int16_t>(sx), static_cast<int16_t>(sy + y0),
                                         static_cast<int16_t>(w), static_cast<int16_t>(rows));
    fui::BitmapRef bitmap;
    bitmap.width = static_cast<uint16_t>(w);
    bitmap.height = static_cast<uint16_t>(rows);
    bitmap.format = fui::BitmapFormat::BW1;
    if (anyMask) {
      bitmap.data = mask;
      screen.target().bitmap(rect, bitmap, fui::BitmapMode::Center, fui::Paint::solid(fui::Color::White));
    }
    if (anyInk) {
      bitmap.data = ink;
      screen.target().bitmap(rect, bitmap, fui::BitmapMode::Center, fui::Paint::solid(fui::Color::Black));
    }
  }
}

bool usable(HalFile& file, char* name, const size_t size) {
  if (file.isDirectory()) return false;
  file.getName(name, size);
  return name[0] != '\0' && name[0] != '.' && FsHelpers::hasBmpExtension(name);
}

int countIn(const char* dir) {
  HalFile folder = Storage.open(dir);
  if (!folder || !folder.isDirectory()) return 0;
  char name[128];
  int count = 0;
  for (HalFile file = folder.openNextFile(); file; file = folder.openNextFile()) {
    if (usable(file, name, sizeof(name))) ++count;
  }
  return count;
}

// The `n`th BMP of `dir`, in the folder's own order.
bool nthIn(const char* dir, const int n, char* name, const size_t size) {
  HalFile folder = Storage.open(dir);
  if (!folder || !folder.isDirectory()) return false;
  int seen = 0;
  for (HalFile file = folder.openNextFile(); file; file = folder.openNextFile()) {
    if (!usable(file, name, size)) continue;
    if (seen++ == n) return true;
  }
  return false;
}

// "my_cat-2.bmp" -> "MY CAT 2"
void caption(const char* file, char* out, const size_t size) {
  size_t n = 0;
  const char* dot = std::strrchr(file, '.');
  for (const char* p = file; *p != '\0' && p != dot && n + 1 < size; ++p) {
    char c = *p;
    if (c == '_' || c == '-') c = ' ';
    if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    out[n++] = c;
  }
  out[n] = '\0';
}

}  // namespace

std::unique_ptr<Activity> JigsawActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return makeUniqueNoThrow<JigsawActivity>(renderer, mappedInput);
}

const kids::Spec& JigsawActivity::spec() const { return kSpec; }

void JigsawActivity::layout(int16_t& boxW, int16_t& boxH) const {
  // playChrome's band and gap above, the margin below, then the status row and
  // the tray under the board.
  boxW = static_cast<int16_t>(renderer.getScreenWidth() - toybox::kMargin * 2);
  boxH =
      static_cast<int16_t>(renderer.getScreenHeight() - toybox::kChromeHeight - toybox::kGutter * 2 - toybox::kMargin -
                           (toybox::kPillHeight + toybox::kGutter) - (kTrayHeight + toybox::kGutter));
  if (boxW > jigsaw::kMaxWidth) boxW = jigsaw::kMaxWidth;
  if (boxH > jigsaw::kMaxHeight) boxH = jigsaw::kMaxHeight;
}

void JigsawActivity::countCard() {
  // Made on first visit, so there is a place to put pictures.
  Storage.ensureDirectoryExists(kPuzzlesDir);
  puzzlesCount = countIn(kPuzzlesDir);
  cardCount = puzzlesCount + countIn(kSleepDir);
  counted = true;
}

bool JigsawActivity::loadCard(const int index) {
  const char* dir = index < puzzlesCount ? kPuzzlesDir : kSleepDir;
  const int n = index < puzzlesCount ? index : index - puzzlesCount;
  char file[128];
  if (!nthIn(dir, n, file, sizeof(file))) return false;
  caption(file, name, sizeof(name));
  char path[160];
  std::snprintf(path, sizeof(path), "%s/%s", dir, file);

  HalFile in;
  if (!Storage.openFileForRead(kTag, path, in)) return false;
  Bitmap bitmap(in);
  if (bitmap.parseHeaders() != BmpReaderError::Ok) return false;
  const int sw = bitmap.getWidth();
  const int sh = bitmap.getHeight();
  if (sw < 1 || sh < 1 || sw > jigsaw::kMaxSource || sh > jigsaw::kMaxSource) return false;
  int16_t boxW = 0;
  int16_t boxH = 0;
  layout(boxW, boxH);
  const jigsaw::Fit f = jigsaw::fit(sw, sh, boxW, boxH);
  auto gray = makeUniqueNoThrow<uint8_t[]>(static_cast<size_t>(sw));
  auto row = makeUniqueNoThrow<uint8_t[]>(static_cast<size_t>(bitmap.getRowBytes()));
  auto shrinker = makeUniqueNoThrow<jigsaw::Shrinker>();
  if (!gray || !row || !shrinker) {
    LOG_ERR(kTag, "OOM: picture rows");
    return false;
  }
  const bool ok = shrinker->run(
      f, [&](const int sy, uint8_t* out) { return bitmap.readRowGray(sy, out, row.get()) == BmpReaderError::Ok; },
      gray.get(), bits.get());
  if (!ok) return false;
  pictureW = f.w;
  pictureH = f.h;
  return true;
}

bool JigsawActivity::loadBuiltIn(const int index) {
  auto art = makeUniqueNoThrow<uint8_t[]>(static_cast<size_t>(kidsart::kBigBytes));
  auto gray = makeUniqueNoThrow<uint8_t[]>(static_cast<size_t>(kidsart::kBigSide));
  auto shrinker = makeUniqueNoThrow<jigsaw::Shrinker>();
  if (!art || !gray || !shrinker || !kidsart::decodeBig(index, art.get())) return false;
  std::snprintf(name, sizeof(name), "THE %s", kidsart::bigLabel(index));
  int16_t boxW = 0;
  int16_t boxH = 0;
  layout(boxW, boxH);
  const jigsaw::Fit f = jigsaw::fit(kidsart::kBigSide, kidsart::kBigSide, boxW, boxH);
  const bool ok = shrinker->run(
      f,
      [&](const int sy, uint8_t* out) {
        for (int x = 0; x < kidsart::kBigSide; ++x) out[x] = kidsart::inkAt(art.get(), x, sy) ? 0 : 255;
        return true;
      },
      gray.get(), bits.get());
  if (!ok) return false;
  pictureW = f.w;
  pictureH = f.h;
  return true;
}

void JigsawActivity::choose(const int index) {
  const int count = pictureCount();
  current = count < 1 ? 0 : ((index % count) + count) % count;
  name[0] = '\0';
  loaded = false;
  ++pictureSerial;
  boardBitsValid = false;
  if (!bits) {
    int16_t boxW = 0;
    int16_t boxH = 0;
    layout(boxW, boxH);
    bitsBytes = jigsaw::strideFor(boxW) * boxH;
    bits = makeUniqueNoThrow<uint8_t[]>(static_cast<size_t>(bitsBytes));
    if (!bits) {
      LOG_ERR(kTag, "OOM: picture");
      return;
    }
  }
  loaded = current < cardCount ? loadCard(current) : loadBuiltIn(current - cardCount);
}

void JigsawActivity::newGame() {
  countCard();
  // After a finished puzzle the chooser opens on the next picture; after one
  // left unfinished, on the same one.
  const int start = jigsaw::solved(game) ? current + 1 : current;
  choosing = true;
  note = nullptr;
  game = jigsaw::Game{};
  choose(start);
}

void JigsawActivity::onSideKey(const bool forward) {
  if (choosing) {
    choose(current + (forward ? 1 : -1));
  } else {
    jigsaw::nextPieces(game, slots());
  }
  changed();
}

fui::Rect JigsawActivity::slotRect(const fui::Rect& area, const int slot) const {
  const int cols = jigsaw::trayColumns(level);
  const int gap = toybox::kGutter / 2;
  const int w = (area.width - gap * (cols - 1)) / cols;
  const int h = (area.height - gap) / 2;
  return fui::makeRect(static_cast<int16_t>(area.x + slot % cols * (w + gap)),
                       static_cast<int16_t>(area.y + slot / cols * (h + gap)), static_cast<int16_t>(w),
                       static_cast<int16_t>(h));
}

void JigsawActivity::onPlayTap(const fui::ActionEvent& event, const int x, const int y) {
  if (choosing) {
    if (event.action == ActionPrevious || event.action == ActionNext) {
      choose(current + (event.action == ActionNext ? 1 : -1));
      changed();
    } else if (event.action == ActionUse && loaded) {
      jigsaw::start(game, level, rng, pictureW, pictureH);
      choosing = false;
      note = nullptr;
      changed();
    }
    return;
  }
  note = nullptr;
  if (event.action == ActionMore) {
    jigsaw::nextPieces(game, slots());
    changed();
    return;
  }
  if (x >= tray.x && y >= tray.y && x < tray.x + tray.width && y < tray.y + tray.height) {
    for (int slot = 0; slot < slots(); ++slot) {
      const fui::Rect r = slotRect(tray, slot);
      if (x >= r.x && y >= r.y && x < r.x + r.width && y < r.y + r.height) {
        if (jigsaw::select(game, slots(), slot)) changed();
        return;
      }
    }
    return;
  }
  if (x >= board.x && y >= board.y && x < board.x + board.width && y < board.y + board.height) {
    if (game.selected < 0) {
      note = "TAP A PIECE FIRST";
      changed();
      return;
    }
    const jigsaw::Drop drop = jigsaw::drop(game, x - board.x, y - board.y);
    if (drop == jigsaw::Drop::Wrong) note = "NOT THERE, TRY AGAIN";
    if (drop != jigsaw::Drop::Nothing) changed();
  }
}

uint32_t JigsawActivity::boardKey() const {
  // FNV-1a over everything renderBoard reads besides the picture itself,
  // which pictureSerial stands for.
  uint32_t h = 2166136261u;
  const auto mix = [&h](const void* data, const size_t size) {
    const auto* p = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < size; ++i) {
      h ^= p[i];
      h *= 16777619u;
    }
  };
  mix(&pictureSerial, sizeof(pictureSerial));
  mix(&pictureW, sizeof(pictureW));
  mix(&pictureH, sizeof(pictureH));
  const uint8_t lv = static_cast<uint8_t>(level);
  mix(&lv, 1);
  mix(&game.cols, 1);
  mix(&game.rows, 1);
  mix(&game.w, sizeof(game.w));
  mix(&game.h, sizeof(game.h));
  mix(game.across, sizeof(game.across));
  mix(game.down, sizeof(game.down));
  mix(game.placed, sizeof(game.placed));
  return h;
}

void JigsawActivity::renderBoard(uint8_t* out) const {
  const int stride = jigsaw::strideFor(pictureW);
  const uint8_t* picture = bits.get();
  // A faint picture in the empty places on the easier two levels, every other
  // dot of the real one, so a young player can see where a piece goes.
  const bool ghost = level != kids::Level::Hard;
  std::memset(out, 0, static_cast<size_t>(stride) * pictureH);
  for (int py = 0; py < pictureH; ++py) {
    uint8_t* row = out + py * stride;
    for (int px = 0; px < pictureW; ++px) {
      const bool ink = jigsaw::inkAt(picture, stride, px, py);
      const int piece = jigsaw::ownerAt(game, cuts, px, py);
      bool black;
      if (piece < 0 || game.placed[piece]) {
        black = ink;
      } else {
        black = jigsaw::onCutAt(game, cuts, piece, px, py) || (ghost && ink && ((px ^ py) & 1) == 0 && (py & 1) == 0);
      }
      if (black) row[px >> 3] |= static_cast<uint8_t>(0x80 >> (px & 7));
    }
  }
}

void JigsawActivity::drawBoard(toybox::Screen& screen, const int x, const int y) {
  if (!jigsaw::cutsMatch(cuts, game)) jigsaw::makeCuts(cuts, game);
  // Same size as `bits`, which already holds a board-sized picture.
  if (!boardBits && bitsBytes > 0) boardBits = makeUniqueNoThrow<uint8_t[]>(static_cast<size_t>(bitsBytes));
  if (boardBits) {
    const uint32_t key = boardKey();
    if (!boardBitsValid || key != boardBitsKey) {
      renderBoard(boardBits.get());
      boardBitsKey = key;
      boardBitsValid = true;
    }
    const fui::Rect rect = fui::makeRect(static_cast<int16_t>(x), static_cast<int16_t>(y),
                                         static_cast<int16_t>(pictureW), static_cast<int16_t>(pictureH));
    fui::BitmapRef bitmap;
    bitmap.width = static_cast<uint16_t>(pictureW);
    bitmap.height = static_cast<uint16_t>(pictureH);
    bitmap.format = fui::BitmapFormat::BW1;
    bitmap.data = boardBits.get();
    screen.target().fill(rect, fui::Paint::solid(fui::Color::White));
    screen.target().bitmap(rect, bitmap, fui::BitmapMode::Center, fui::Paint::solid(fui::Color::Black));
    return;
  }
  // No memory for the cache: draw from the pieces, a band at a time.
  const int stride = jigsaw::strideFor(pictureW);
  const uint8_t* picture = bits.get();
  const bool ghost = level != kids::Level::Hard;
  paint(screen, x, y, pictureW, pictureH, [&](const int px, const int py) {
    const bool ink = jigsaw::inkAt(picture, stride, px, py);
    const int piece = jigsaw::ownerAt(game, cuts, px, py);
    if (piece < 0 || game.placed[piece]) return ink ? Texel::Black : Texel::White;
    if (jigsaw::onCutAt(game, cuts, piece, px, py)) return Texel::Black;
    if (ghost && ink && ((px ^ py) & 1) == 0 && (py & 1) == 0) return Texel::Black;
    return Texel::White;
  });
}

void JigsawActivity::drawTray(toybox::Screen& screen, const fui::Rect& area) {
  if (!jigsaw::cutsMatch(cuts, game)) jigsaw::makeCuts(cuts, game);
  const int stride = jigsaw::strideFor(pictureW);
  const uint8_t* picture = bits.get();
  for (int slot = 0; slot < slots(); ++slot) {
    const int piece = jigsaw::trayPiece(game, slots(), slot);
    if (piece < 0) continue;
    const fui::Rect r = slotRect(area, slot);
    const jigsaw::Box box = jigsaw::pieceBox(game, piece);
    const int bw = box.width();
    const int bh = box.height();
    if (bw < 1 || bh < 1) continue;
    // As large as the slot allows, never larger than on the board.
    const int roomW = r.width - 10;
    const int roomH = r.height - 10;
    int dw = bw;
    int dh = bh;
    if (dw > roomW || dh > roomH) {
      if (static_cast<int32_t>(bw) * roomH > static_cast<int32_t>(bh) * roomW) {
        dw = roomW;
        dh = bh * roomW / bw;
      } else {
        dh = roomH;
        dw = bw * roomH / bh;
      }
    }
    if (dw < 1 || dh < 1 || dw > jigsaw::kMaxWidth) continue;
    const int cut = (bw + dw - 1) / dw;
    // The picture column of each drawn column, worked out once, not per pixel.
    int16_t* pxOf = trayColumn;
    for (int dx = 0; dx < dw; ++dx) pxOf[dx] = static_cast<int16_t>(box.x0 + dx * bw / dw);
    int lastDy = -1;
    int py = 0;
    paint(screen, r.x + (r.width - dw) / 2, r.y + (r.height - dh) / 2, dw, dh, [&](const int dx, const int dy) {
      const int px = pxOf[dx];
      if (dy != lastDy) {
        lastDy = dy;
        py = box.y0 + dy * bh / dh;
      }
      if (jigsaw::ownerAt(game, cuts, px, py) != piece) return Texel::Clear;
      if (jigsaw::onCutAt(game, cuts, piece, px, py, cut)) return Texel::Black;
      return jigsaw::inkAt(picture, stride, px, py) ? Texel::Black : Texel::White;
    });
    if (piece == game.selected) screen.target().stroke(r, fui::Paint::solid(fui::Color::Black), 4);
  }
}

void JigsawActivity::buildChooser(toybox::Screen& screen) {
  char right[32];
  std::snprintf(right, sizeof(right), "%d OF %d", current + 1, pictureCount());
  kidsui::playChrome(screen, "PICK A PICTURE", right);
  if (loaded) {
    kidsui::actionPill(screen, "PLAY WITH THIS ONE", ActionUse);
  } else {
    kidsui::statusPill(screen, bits ? "CANNOT READ THIS ONE" : "NOT ENOUGH MEMORY");
  }
  // < NAME >
  const fui::Rect row = screen.takeBottom(toybox::kPillHeight, toybox::kGutter);
  constexpr int16_t kArrow = 96;
  fui::ButtonProps previous;
  previous.label = "<";
  previous.action = ActionPrevious;
  screen.button(previous, fui::makeRect(row.x, row.y, kArrow, row.height));
  fui::ButtonProps next;
  next.label = ">";
  next.action = ActionNext;
  screen.button(next, fui::makeRect(static_cast<int16_t>(row.right() - kArrow), row.y, kArrow, row.height));
  kidsui::line(screen,
               fui::makeRect(static_cast<int16_t>(row.x + kArrow + toybox::kGutter), row.y,
                             static_cast<int16_t>(row.width - (kArrow + toybox::kGutter) * 2), row.height),
               name, toybox::kUiFont);
  if (cardCount == 0) {
    kidsui::line(screen, screen.takeTop(26, toybox::kGutter), "PUT BMP PICTURES IN /PUZZLES ON THE CARD",
                 toybox::kTileFont);
  }
  if (!loaded) return;
  const fui::Rect area = screen.body();
  const int x = area.x + (area.width - pictureW) / 2;
  const int y = area.y + (area.height - pictureH) / 2;
  const int stride = jigsaw::strideFor(pictureW);
  const uint8_t* picture = bits.get();
  paint(screen, x, y, pictureW, pictureH, [&](const int px, const int py) {
    return jigsaw::inkAt(picture, stride, px, py) ? Texel::Black : Texel::White;
  });
  screen.target().stroke(fui::makeRect(static_cast<int16_t>(x - 3), static_cast<int16_t>(y - 3),
                                       static_cast<int16_t>(pictureW + 6), static_cast<int16_t>(pictureH + 6)),
                         fui::Paint::solid(fui::Color::Black), 2);
}

void JigsawActivity::buildPlay(toybox::Screen& screen) {
  if (choosing) {
    buildChooser(screen);
    return;
  }
  char right[32];
  std::snprintf(right, sizeof(right), "%d OF %d", jigsaw::pieceCount(game) - game.trayCount, jigsaw::pieceCount(game));
  kidsui::playChrome(screen, "JIGSAW", right);

  const char* status = note != nullptr ? note : game.selected >= 0 ? "TAP WHERE IT GOES" : "TAP A PIECE";
  if (jigsaw::morePieces(game, slots())) {
    // The status on the left, MORE PIECES on the right.
    const fui::Rect row = screen.takeBottom(toybox::kPillHeight, toybox::kGutter);
    constexpr int16_t kMore = 190;
    fui::ButtonProps more;
    more.label = "MORE PIECES";
    more.action = ActionMore;
    screen.button(more, fui::makeRect(static_cast<int16_t>(row.right() - kMore), row.y, kMore, row.height));
    kidsui::line(screen,
                 fui::makeRect(row.x, row.y, static_cast<int16_t>(row.width - kMore - toybox::kGutter), row.height),
                 status, toybox::kUiFont, fui::TextAlign::Left);
  } else {
    kidsui::statusPill(screen, status);
  }
  tray = screen.takeBottom(kTrayHeight, toybox::kGutter);
  const fui::Rect area = screen.body();
  board = fui::makeRect(static_cast<int16_t>(area.x + (area.width - pictureW) / 2),
                        static_cast<int16_t>(area.y + (area.height - pictureH) / 2), static_cast<int16_t>(pictureW),
                        static_cast<int16_t>(pictureH));
  drawBoard(screen, board.x, board.y);
  screen.target().stroke(fui::makeRect(static_cast<int16_t>(board.x - 3), static_cast<int16_t>(board.y - 3),
                                       static_cast<int16_t>(board.width + 6), static_cast<int16_t>(board.height + 6)),
                         fui::Paint::solid(fui::Color::Black), 2);
  drawTray(screen, tray);
}

void JigsawActivity::drawResult(toybox::Screen& screen, const fui::Rect& area) {
  if (bits) kidsui::picture(screen, area, bits.get(), pictureW, pictureH);
}

void JigsawActivity::resultLine(char* out, const size_t size) const {
  const int pieces = jigsaw::pieceCount(game);
  if (game.wrong == 0) {
    std::snprintf(out, size, "%d PIECES, NOT ONE WRONG", pieces);
  } else {
    std::snprintf(out, size, "%d PIECES, %d WRONG TRIES", pieces, game.wrong);
  }
}
