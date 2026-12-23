#!/bin/sh
# Builds AdvCiv's 64-bit game core with OpenCiv4's game-core CMake and packs its zip, on macOS and Linux:
#
#   tools/package.sh <openciv4-dll checkout> <Python 2.7 folder> <pybind11 2.9.2 folder> <out folder>
#
# Out: <out>/advciv-core-<system>.zip (Assets: the core and its readme; none of AdvCiv's own files).
# It stops if the core lacks a function the engine calls (tools/needed-names.txt).
set -eu
GAMECORE=$1 PY=$2 PYBIND=$3 OUT=$4
HERE=$(cd "$(dirname "$0")/.." && pwd)
BUILD=$HERE/build
case $(uname -s)-$(uname -m) in
	Darwin-arm64) SYSTEM=macos-arm64 ;;
	Linux-x86_64) SYSTEM=linux-x64 ;;
	*) echo "use the workflow's Windows job on Windows" >&2; exit 1 ;;
esac

# (-fwrapv: a whole number that grows too large wraps, as with Microsoft's compiler: the same game on every system)
cmake -S "$GAMECORE" -B "$BUILD" -G Ninja -DCMAKE_BUILD_TYPE=Release -DOC4_LTO=OFF -DCMAKE_CXX_FLAGS=-fwrapv \
	-DOC4_PYTHON27_DIR="$PY" -DOC4_PYBIND11_DIR="$PYBIND" -DOC4_MOD_SOURCE_DIR="$HERE/CvGameCoreDLL"
cmake --build "$BUILD" --target CvGameCoreDLL_mod

core=$(ls "$BUILD"/mod/libCvGameCoreDLL-*.dylib "$BUILD"/mod/libCvGameCoreDLL-*.so 2>/dev/null | head -n 1)
CORE=$(basename "$core")
if [ "$SYSTEM" = macos-arm64 ]; then
	nm -gU "$core" | awk '{ print $3 }' | LC_ALL=C sort -u > "$BUILD/has.txt"
	LC_ALL=C sort -u "$HERE/tools/needed-names.txt" > "$BUILD/needed.txt"
else	# (no underscore before a name; those with a type of the Mac's standard library are spelled otherwise)
	nm -D --defined-only "$core" | awk '{ print $3 }' | LC_ALL=C sort -u > "$BUILD/has.txt"
	grep -v 'St3__1' "$HERE/tools/needed-names.txt" | sed 's/^_//' | LC_ALL=C sort -u > "$BUILD/needed.txt"
fi
LC_ALL=C comm -23 "$BUILD/needed.txt" "$BUILD/has.txt" > "$BUILD/missing.txt"
if [ -s "$BUILD/missing.txt" ]; then
	echo "The core lacks functions the engine calls:" >&2
	c++filt < "$BUILD/missing.txt" >&2
	exit 1
fi
echo "every one of the $(wc -l < "$BUILD/needed.txt") functions is there"

STAGE=$BUILD/stage
rm -rf "$STAGE" && mkdir -p "$STAGE/Assets" "$OUT"
cp "$core" "$STAGE/Assets/$CORE"
cp "$HERE/CORE-README.txt" "$STAGE/Assets/AdvCiv-x64-README.txt"
if [ "$SYSTEM" = macos-arm64 ]; then
	# Python through @rpath, as OpenCiv4's own game core names it: the engine's copy is used.
	install_name_tool -change "$(otool -L "$STAGE/Assets/$CORE" | awk '/libpython2.7/ { print $1 }')" @rpath/libpython2.7.dylib "$STAGE/Assets/$CORE"
	codesign --force --sign - "$STAGE/Assets/$CORE"
else
	patchelf --remove-rpath "$STAGE/Assets/$CORE"
fi
rm -f "$OUT/advciv-core-$SYSTEM.zip"
(cd "$STAGE" && zip -qrX "$OUT/advciv-core-$SYSTEM.zip" Assets)
echo "$OUT/advciv-core-$SYSTEM.zip"
