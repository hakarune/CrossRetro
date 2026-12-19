#!/bin/sh
# Builds and runs the kids games' rules tests: every <Name>Core.h under
# src/apps_local/kids, the shared art decoder, and the screens built against
# FreeInkUI with no device. Freestanding C++17.
set -e
cd "$(dirname "$0")"
BUILD_DIR="${TMPDIR:-/tmp}/$(basename "${CXX:-c++}")-kids-tests-$(cd ../.. && pwd | cksum | cut -d" " -f1)"
mkdir -p "$BUILD_DIR"
SRC=../../src/apps_local/kids
SDK=../../freeink-sdk/libs/ui/FreeInkUI
ICONS=../../freeink-sdk/libs/assets/Icons
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -Wno-comment -O1 -I$SRC -I"$SDK/include" -I"$ICONS/include" \
  test_kids.cpp $SRC/KidsArt.cpp $SRC/KidsScreens.cpp "$SDK/src/FreeInkUI.cpp" \
  -o "$BUILD_DIR/test_kids"
"$BUILD_DIR/test_kids" "$@"
