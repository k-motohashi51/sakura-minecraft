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
# e² studio rewrites env-hash in language.settings.xml depending on
# whether it is launched from GUI or CLI.
#
# Preserve the file as it was immediately before this build so that
# running this script does not leave the Git working tree dirty.
# ----------------------------------------------------------------------

SETTINGS_BACKUP="$(mktemp)"
cp -p "$SETTINGS" "$SETTINGS_BACKUP"

cleanup() {
    cp -p "$SETTINGS_BACKUP" "$SETTINGS"
    rm -f "$SETTINGS_BACKUP"
}

trap cleanup EXIT

# Remove any previous output so a stale binary cannot be mistaken
# for the result of this build.
rm -f "$BIN"

echo "=== GR-SAKURA clean build ==="
echo "Project   : $PROJECT"
echo "Config    : $CONFIG"
echo "Workspace : $WORKSPACE"
echo

# ----------------------------------------------------------------------
# Clean Build
# ----------------------------------------------------------------------

"$E2STUDIO" \
    -nosplash \
    --launcher.suppressErrors \
    -consolelog \
    -application org.eclipse.cdt.managedbuilder.core.headlessbuild \
    -data "$WORKSPACE" \
    -cleanBuild "$PROJECT/$CONFIG"

# ----------------------------------------------------------------------
# Verify output
# ----------------------------------------------------------------------

if [[ ! -f "$BIN" ]]; then
    echo
    echo "ERROR: binary was not generated:" >&2
    echo "  $BIN" >&2
    exit 1
fi

echo
echo "=== Build complete ==="
ls -lh "$BIN"

