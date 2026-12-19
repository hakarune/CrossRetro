#!/usr/bin/env python3
"""Builds the kids games' pictures into src/apps_local/kids/KidsArtData.h.

The art is the owner's own, from two of their other projects:

  card-corner        (MIT)      assets/Designing/New Objects and Animals/*.svg,
                                 godot/assets/cards/backs/*.png, the Old Maid face
  childsplay-modern  (GPL-3.0)  assets/designing/New animals/SVG/*.svg,
                                 assets/designing/New Objects/SVG/*.svg

Two steps, because the source SVGs are traced artwork of 1 to 2 MB each:

  1. --prepare renders the chosen sources (Inkscape for SVG) into small
     greyscale PNGs under assets_local/kids/, which ARE committed. It needs the
     two repositories checked out beside this one (or --card-corner and
     --childsplay pointing at them). Run it only to change the picture list.
  2. With no flag, the committed PNGs become 1-bit arrays. Needs Pillow only.

Every picture was chosen by rendering it at card size both thresholded and
dithered, and looking: thresholding wins at every size (the art is bold line
work, and dither turns its shading into noise), and the legacy Childsplay pool
is left out because it does not survive one bit at all.

  python tools_local/kids/gen_kids_art.py [--prepare]
"""

import argparse
import os
import pathlib
import subprocess
import sys

from PIL import Image, ImageFilter, ImageOps

ROOT = pathlib.Path(__file__).resolve().parents[2]
ASSETS = ROOT / "assets_local" / "kids"
OUT = ROOT / "src" / "apps_local" / "kids" / "KidsArtData.h"

CC = "cc"  # card-corner, New Objects and Animals
CSA = "csa"  # childsplay-modern, New animals
CSO = "cso"  # childsplay-modern, New Objects

# The card pictures: (label, set, file stem). The label is what a card says
# under its picture and what Go Fish asks for, so it is one short word a
# six-year-old can be read. Order is the order games take them in: the first
# ones are the most distinct silhouettes, because the shortest games use only
# the front of the list.
CARDS = [
    ("CAT", CSA, "Cat-1"),
    ("DOG", CSA, "Dog-1"),
    ("FISH", CSA, "Fish"),
    ("PIG", CSA, "Pig1"),
    ("COW", CSA, "Cow1"),
    ("FROG", CSA, "Frog-1"),
    ("LION", CSA, "Lion"),
    ("PANDA", CSA, "Panda1"),
    ("PENGUIN", CSA, "Penguin1"),
    ("MONKEY", CSA, "Monkey"),
    ("ELEPHANT", CSA, "Elephant"),
    ("FOX", CSA, "Fox"),
    ("OWL", CC, "Owl"),
    ("RABBIT", CC, "Rabbit"),
    ("DUCK", CC, "Duck"),
    ("GIRAFFE", CC, "Giraffe"),
    ("ZEBRA", CC, "Zebra"),
    ("SHEEP", CSA, "Sheep"),
    ("WHALE", CSA, "WHale"),
    ("SNAKE", CSA, "Snake"),
    ("KOALA", CSA, "Koala"),
    ("KANGAROO", CSA, "Kangaroo"),
    ("DINOSAUR", CSA, "Dinosaur"),
    ("TURTLE", CSA, "Tortoise"),
    ("OCTOPUS", CC, "Octopus"),
    ("UNICORN", CC, "Unicorn"),
    ("SNAIL", CC, "Snail"),
    ("HEDGEHOG", CC, "Hedgehog"),
    ("APPLE", CC, "Apple"),
    ("STAR", CC, "Star"),
    ("SUN", CC, "Sun"),
    ("MOON", CC, "Moon"),
    ("KITE", CC, "Kite"),
    ("ROCKET", CSO, "Rocket"),
    ("BOAT", CSO, "Boat"),
    ("CAR", CSO, "Car"),
    ("BICYCLE", CC, "Bicycle"),
    ("ICE CREAM", CC, "Ice-cream"),
    ("UMBRELLA", CC, "Umbrella"),
    ("ROBOT", CC, "Robot"),
]

# The big pictures, for Colouring, Dot to Dot and the sliding puzzle. These are
# the outline-style animals: white inside a closed black line, which is what a
# tap-to-fill colouring page needs (the bold card art is mostly solid black,
# with nothing left to colour in).
BIG = [
    ("COW", CSA, "cow"),
    ("PIG", CSA, "pig"),
    ("FROG", CSA, "frog"),
    ("PANDA", CSA, "panda"),
    ("PENGUIN", CSA, "penguin"),
    ("SHEEP", CSA, "sheep1"),
    ("HORSE", CSA, "horse"),
    ("ROOSTER", CSA, "rooster"),
    ("HIPPO", CSA, "hippopotamus"),
    ("TURTLE", CSA, "turtle (land)"),
    ("CHICK", CSA, "chick"),
    ("AXOLOTL", CSA, "Axolotll"),
]

CARD_SIDE = 80
BIG_SIDE = 200
BACK_W, BACK_H = 64, 92
DOTS = 40

SOURCES = {
    CC: ("card-corner", "assets/Designing/New Objects and Animals"),
    CSA: ("childsplay-modern", "assets/designing/New animals/SVG"),
    CSO: ("childsplay-modern", "assets/designing/New Objects/SVG"),
}
BACKS = [("FISH", "godot/assets/cards/backs/go_fish.png"), ("CIRCUIT", "godot/assets/cards/backs/memory.png"),
         ("MAID", "godot/assets/cards/backs/old_maid.png")]
MAID_FACE = "godot/assets/cards/fronts/old_maid.png"


def slug(label):
    return label.lower().replace(" ", "_")


def prepare(card_corner, childsplay):
    repos = {"card-corner": card_corner, "childsplay-modern": childsplay}
    ASSETS.mkdir(parents=True, exist_ok=True)
    jobs = []
    for prefix, items, height in (("card", CARDS, 320), ("big", BIG, 480)):
        for label, source, stem in items:
            repo, sub = SOURCES[source]
            svg = repos[repo] / sub / (stem + ".svg")
            if not svg.exists():
                sys.exit(f"missing source: {svg}")
            out = ASSETS / f"{prefix}_{slug(label)}.png"
            jobs.append((svg, out, height))
    commands = []
    for svg, out, height in jobs:
        commands.append(f"file-open:{svg.as_posix()}; export-filename:{out.as_posix()}; "
                        f"export-height:{height}; export-do; file-close")
    subprocess.run(["inkscape", "--shell"], input="\n".join(commands) + "\nquit\n", text=True, check=True,
                   capture_output=True)
    for _, out, _ in jobs:
        flatten(Image.open(out)).save(out, optimize=True)
    for label, rel in BACKS:
        flatten(Image.open(card_corner / rel)).save(ASSETS / f"back_{slug(label)}.png", optimize=True)
    flatten(Image.open(card_corner / MAID_FACE)).save(ASSETS / "card_old_maid.png", optimize=True)


def flatten(image):
    """Greyscale on white, whatever the source's alpha."""
    image = image.convert("RGBA")
    ground = Image.new("RGBA", image.size, "white")
    ground.alpha_composite(image)
    return ground.convert("L")


def fit(image, width, height, margin=0):
    """Contained, centred on white, autocontrasted, then thresholded."""
    image = ImageOps.autocontrast(image, cutoff=1)
    box = image.copy()
    box.thumbnail((width - margin * 2, height - margin * 2), Image.LANCZOS)
    canvas = Image.new("L", (width, height), 255)
    canvas.paste(box, ((width - box.width) // 2, (height - box.height) // 2))
    return canvas.point(lambda v: 0 if v < 150 else 255)


def pack(image):
    """BW1, MSB first, row-major, a set bit is ink."""
    width, height = image.size
    pixels = image.load()
    out = bytearray()
    for y in range(height):
        for x0 in range(0, width, 8):
            byte = 0
            for bit in range(8):
                x = x0 + bit
                if x < width and pixels[x, y] == 0:
                    byte |= 0x80 >> bit
            out.append(byte)
    return bytes(out)


def rle(image):
    """Alternating run lengths, white first. One byte for a run under 128, else
    two (high bit set on the first, seven bits each, big end first)."""
    runs = []
    ink = False
    count = 0
    for value in image.get_flattened_data():
        if (value == 0) == ink:
            count += 1
            continue
        runs.append(count)
        ink = not ink
        count = 1
    runs.append(count)
    out = bytearray()

    def emit(run):
        if run < 0x80:
            out.append(run)
        else:
            out.extend([0x80 | (run >> 7), run & 0x7F])

    for run in runs:
        while run > 0x3FFF:
            emit(0x3FFF)
            emit(0)  # an empty run of the other colour, so the colours stay in step
            run -= 0x3FFF
        emit(run)
    return bytes(out)


def outline_dots(image):
    """DOTS points round the outside of the picture's silhouette, clockwise from
    the top, evenly spaced by distance along the edge."""
    width, height = image.size
    ink = [[image.getpixel((x, y)) == 0 for x in range(width)] for y in range(height)]
    # The silhouette is everything the outside cannot reach.
    outside = [[False] * width for _ in range(height)]
    stack = [(x, y) for x in range(width) for y in (0, height - 1)] + [(x, y) for y in range(height)
                                                                         for x in (0, width - 1)]
    while stack:
        x, y = stack.pop()
        if x < 0 or y < 0 or x >= width or y >= height or outside[y][x] or ink[y][x]:
            continue
        outside[y][x] = True
        stack += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    solid = [[not outside[y][x] for x in range(width)] for y in range(height)]
    # Moore-neighbour trace from the topmost, then leftmost, solid pixel.
    start = next((x, y) for y in range(height) for x in range(width) if solid[y][x])
    ring = [(1, 0), (1, 1), (0, 1), (-1, 1), (-1, 0), (-1, -1), (0, -1), (1, -1)]
    path = [start]
    current, came = start, 6
    for _ in range(width * height):
        found = None
        for step in range(8):
            d = (came + 6 + step) % 8
            nx, ny = current[0] + ring[d][0], current[1] + ring[d][1]
            if 0 <= nx < width and 0 <= ny < height and solid[ny][nx]:
                found, came = (nx, ny), d
                break
        if found is None or found == start:
            break
        path.append(found)
        current = found
    lengths = [0.0]
    for a, b in zip(path, path[1:] + path[:1]):
        lengths.append(lengths[-1] + ((a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2) ** 0.5)
    total = lengths[-1]
    dots = []
    index = 0
    for k in range(DOTS):
        want = total * k / DOTS
        while lengths[index + 1] < want:
            index += 1
        dots.append(path[index % len(path)])
    return dots


def array(name, data):
    lines = [f"inline constexpr uint8_t {name}[] = {{"]
    for i in range(0, len(data), 16):
        lines.append("    " + ", ".join(f"0x{b:02X}" for b in data[i:i + 16]) + ",")
    lines.append("};")
    return "\n".join(lines)


def generate():
    parts = [
        "// THIS FILE IS AUTOGENERATED, DO NOT EDIT MANUALLY",
        "// Generated by tools_local/kids/gen_kids_art.py from assets_local/kids/.",
        "// Art: the owner's card-corner (MIT) and childsplay-modern (GPL-3.0).",
        "",
        "#pragma once",
        "#include <cstddef>",
        "#include <cstdint>",
        "",
        "namespace kidsart {",
        "namespace data {",
        "",
        f"inline constexpr int kCardSide = {CARD_SIDE};",
        f"inline constexpr int kBigSide = {BIG_SIDE};",
        f"inline constexpr int kBackWidth = {BACK_W};",
        f"inline constexpr int kBackHeight = {BACK_H};",
        f"inline constexpr int kDots = {DOTS};",
        "",
    ]
    for label, _, _ in CARDS + [("OLD MAID", None, None)]:
        image = fit(Image.open(ASSETS / f"card_{slug(label)}.png"), CARD_SIDE, CARD_SIDE, margin=2)
        parts.append(array(f"kCard_{slug(label)}", pack(image)))
    for label, _ in BACKS:
        image = fit(Image.open(ASSETS / f"back_{slug(label)}.png"), BACK_W, BACK_H)
        parts.append(array(f"kBack_{slug(label)}", pack(image)))
    for label, _, _ in BIG:
        image = fit(Image.open(ASSETS / f"big_{slug(label)}.png"), BIG_SIDE, BIG_SIDE, margin=4)
        # A line one pixel thicker closes the hairline gaps thresholding leaves
        # in an outline, which a colouring fill would otherwise leak through.
        image = image.filter(ImageFilter.MinFilter(3))
        parts.append(array(f"kBig_{slug(label)}", rle(image)))
        dots = outline_dots(image)
        parts.append(array(f"kDots_{slug(label)}", bytes(v for point in dots for v in point)))
    parts.append("")
    parts.append("struct Card {\n  const char* label;\n  const uint8_t* bits;\n};")
    parts.append("inline constexpr Card kCards[] = {")
    for label, _, _ in CARDS:
        parts.append(f'    {{"{label}", kCard_{slug(label)}}},')
    parts.append("};")
    parts.append('inline constexpr Card kOldMaid = {"OLD MAID", kCard_old_maid};')
    parts.append("inline constexpr const uint8_t* kBacks[] = {" +
                 ", ".join(f"kBack_{slug(label)}" for label, _ in BACKS) + "};")
    parts.append("struct Big {\n  const char* label;\n  const uint8_t* rle;\n  size_t rleBytes;\n"
                 "  const uint8_t* dots;\n};")
    parts.append("inline constexpr Big kBigs[] = {")
    for label, _, _ in BIG:
        s = slug(label)
        parts.append(f'    {{"{label}", kBig_{s}, sizeof(kBig_{s}), kDots_{s}}},')
    parts.append("};")
    parts.append("")
    parts.append("}  // namespace data")
    parts.append("}  // namespace kidsart")
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text("\n".join(parts) + "\n", encoding="utf-8", newline="\n")
    # The header is committed, so it must pass the repository's clang-format
    # check like any other source file.
    try:
        subprocess.run(["clang-format", "-i", str(OUT)], check=True)
    except (OSError, subprocess.CalledProcessError):
        print(f"clang-format failed or is missing: run it on {OUT} before committing", file=sys.stderr)
    print(f"wrote {OUT.relative_to(ROOT)}: {len(CARDS)} cards, {len(BACKS)} backs, {len(BIG)} big pictures")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--prepare", action="store_true")
    parser.add_argument("--card-corner", type=pathlib.Path, default=ROOT.parent / "card-corner")
    parser.add_argument("--childsplay", type=pathlib.Path, default=ROOT.parent / "childsplay-modern")
    args = parser.parse_args()
    if args.prepare:
        prepare(args.card_corner, args.childsplay)
    generate()


if __name__ == "__main__":
    main()
