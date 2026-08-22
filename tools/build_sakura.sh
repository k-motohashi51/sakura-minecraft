#!/bin/bash
set -euo pipefail

# Repository root
REPO="$(cd "$(dirname "$0")/.." && pwd)"

# e² studio
E2STUDIO="/Applications/e2studio.app/Contents/MacOS/e2studio"
WORKSPACE="$HOME/e2_studio/workspace"

# Project
PROJECT="sakura_sketch"
CONFIG="ReleaseBin"

# Files
SETTINGS="$REPO/platform/sakura/.settings/language.settings.xml"
BIN="$REPO/platform/sakura/ReleaseBin/sakura_sketch.bin"

# ----------------------------------------------------------------------
# Checks
# ----------------------------------------------------------------------

if [[ ! -x "$E2STUDIO" ]]; then
    echo "ERROR: e² studio not found: $E2STUDIO" >&2
    exit 1
fi

if [[ ! -d "$WORKSPACE/.metadata" ]]; then
    echo "ERROR: e² studio workspace not found: $WORKSPACE" >&2
    exit 1
fi

if [[ ! -f "$SETTINGS" ]]; then
    echo "ERROR: language.settings.xml not found: $SETTINGS" >&2
    exit 1
fi

# ----------------------------------------------------------------------
# Preserve language.settings.xml
# ----------------------------------------------------------------------

SETTINGS_BACKUP="$(mktemp -t sakura-settings)"
LOG="$(mktemp -t sakura-build)"

cp -p "$SETTINGS" "$SETTINGS_BACKUP"

cleanup() {
    if [[ -f "$SETTINGS_BACKUP" ]]; then
        cp -p "$SETTINGS_BACKUP" "$SETTINGS"
        rm -f "$SETTINGS_BACKUP"
    fi
}

trap cleanup EXIT

# Remove stale binary.
rm -f "$BIN"

echo "Building GR-SAKURA ($PROJECT/$CONFIG)..."

START=$SECONDS

# ----------------------------------------------------------------------
# Clean Build
#
# Keep e² studio output in a temporary log.
# ----------------------------------------------------------------------

set +e

"$E2STUDIO" \
    -nosplash \
    --launcher.suppressErrors \
    -consolelog \
    -application org.eclipse.cdt.managedbuilder.core.headlessbuild \
    -data "$WORKSPACE" \
    -cleanBuild "$PROJECT/$CONFIG" \
    >"$LOG" 2>&1

BUILD_STATUS=$?

set -e

# ----------------------------------------------------------------------
# Check result
# ----------------------------------------------------------------------

FINAL_RESULT="$(grep 'Build Finished\.' "$LOG" | tail -n 1 || true)"

BUILD_FAILED=0

if [[ $BUILD_STATUS -ne 0 ]]; then
    BUILD_FAILED=1
fi

if [[ ! -f "$BIN" ]]; then
    BUILD_FAILED=1
fi

if [[ "$FINAL_RESULT" != *"0 errors"* ]]; then
    BUILD_FAILED=1
fi

if [[ $BUILD_FAILED -ne 0 ]]; then
    echo
    echo "ERROR: GR-SAKURA build failed." >&2
    echo

    # Show likely relevant error lines.
    grep -Ein \
        'error:|fatal:|undefined reference|No such file|not found|make: \*\*\*|Build Failed|Build Finished' \
        "$LOG" >&2 || true

    echo
    echo "Full log:"
    echo "  $LOG"

    exit 1
fi

# ----------------------------------------------------------------------
# Success summary
# ----------------------------------------------------------------------

MEMORY="$(grep '^Memory:' "$LOG" | tail -n 1 || true)"
SIZE="$(du -h "$BIN" | awk '{print $1}')"
ELAPSED=$((SECONDS - START))

rm -f "$LOG"

echo
echo "Build complete"
echo "  Target: $PROJECT/$CONFIG"
echo "  Binary: $BIN ($SIZE)"
echo "  Time  : ${ELAPSED}s"

if [[ -n "$MEMORY" ]]; then
    echo "  $MEMORY"
fi
