#!/bin/bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
project="$root/platform/sakura"
launcher="${E2STUDIO:-/Applications/e2studio.app/Contents/MacOS/e2studio}"
if [[ ! -x "$launcher" ]]; then
    echo "Set E2STUDIO to the e2 studio executable." >&2
    exit 1
fi

workspace="$(mktemp -d "${TMPDIR:-/tmp}/sakura-minecraft.XXXXXXXX")"
settings="$project/.settings/language.settings.xml"
cp -p "$settings" "$workspace/language.settings.xml"
cleanup() {
    cp -p "$workspace/language.settings.xml" "$settings"
    rm -rf "$workspace"
}
trap cleanup EXIT
touch "$workspace/build-start"
action=-build
if [[ -f "$project/ReleaseBin/makefile" ]]; then
    action=-cleanBuild
fi

log="$workspace/build.log"
# プロジェクトのインポート時に e² studio が設定ファイルを書き換える前に記録する。
if changes="$(git -C "$root" status --porcelain 2>/dev/null)"; then
    if [[ -z "$changes" ]]; then
        export SAKURA_BUILD_DIRTY=NO
    else
        export SAKURA_BUILD_DIRTY=YES
    fi
fi
echo "Building sakura_sketch/ReleaseBin..."
if ! "$launcher" -nosplash --launcher.suppressErrors -consolelog \
    -application org.eclipse.cdt.managedbuilder.core.headlessbuild \
    -data "$workspace" -import "$project" "$action" sakura_sketch/ReleaseBin >"$log" 2>&1 ||
    ! awk '/Build (Finished|Failed)\./ { ok = /Build Finished\.[[:space:]]+0 errors([,[:space:]]|$)/ }
           END { exit !ok }' "$log"; then
    grep -Ei 'error:|fatal:|undefined reference|No such file|Build Failed|Build Finished|not found' "$log" >&2 || true
    exit 1
fi

for ext in bin elf map; do
    artifact="$project/ReleaseBin/sakura_sketch.$ext"
    if [[ ! -s "$artifact" || ! "$artifact" -nt "$workspace/build-start" ]]; then
        echo "ReleaseBin did not produce a new $artifact" >&2
        exit 1
    fi
done
awk '/^Memory:|Build Finished\./ {print}' "$log"
echo "Firmware: $project/ReleaseBin/sakura_sketch.bin"
