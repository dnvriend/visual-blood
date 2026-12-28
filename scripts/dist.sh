#!/usr/bin/env bash
set -euo pipefail

APP_NAME="${1:?APP_NAME required}"
CLI_BIN="${2:?CLI_BIN required}"
INCLUDE_GUI="${3:-no}"

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

sign_bin() {
    local bin="$1"
    strip "$bin"
    # Required on macOS arm64: strip invalidates the linker's ad-hoc signature (exit 137 without re-sign).
    codesign --force --sign - "$bin"
    codesign --verify --strict "$bin"
}

echo ">>> Packaging CLI: dist/${CLI_BIN}"
sign_bin "dist/${CLI_BIN}"

echo ">>> Building fat static driver archive: dist/libvisual_blood_fat.a"
FAT_INPUTS=()
if [[ -f "dist/libvisual_blood_drivers.a" ]]; then
    FAT_INPUTS+=("dist/libvisual_blood_drivers.a")
fi
BSK_LIB="/Users/dennisvriend/projects/blood-swift-kit/pkg/blood_swift_kit/lib/libBloodSwiftKit.a"
if [[ -f "$BSK_LIB" ]]; then
    FAT_INPUTS+=("$BSK_LIB")
fi
if (( ${#FAT_INPUTS[@]} > 0 )); then
    /usr/bin/libtool -static -o "dist/libvisual_blood_fat.a" "${FAT_INPUTS[@]}"
fi

if [[ "$INCLUDE_GUI" == "yes" ]]; then
    echo ">>> Packaging macOS GUI bundle: dist/${APP_NAME}.app"
    APP_STAGE="dist/.${APP_NAME}.app.staging"
    rm -rf "$APP_STAGE" "dist/${APP_NAME}.app"
    mkdir -p "$APP_STAGE/Contents/MacOS" "$APP_STAGE/Contents/Resources"

    cp "dist/${CLI_BIN}-gui" "$APP_STAGE/Contents/MacOS/${CLI_BIN}"
    strip "$APP_STAGE/Contents/MacOS/${CLI_BIN}"

    cp "macos/Info.plist" "$APP_STAGE/Contents/Info.plist"
    plutil -lint "$APP_STAGE/Contents/Info.plist" >/dev/null

    if [[ -f "macos/AppIcon.icns" ]]; then
        cp "macos/AppIcon.icns" "$APP_STAGE/Contents/Resources/AppIcon.icns"
    fi
    if [[ -f "dist/libvisual_blood_fat.a" ]]; then
        cp "dist/libvisual_blood_fat.a" "$APP_STAGE/Contents/Resources/libvisual_blood_fat.a"
    fi

    codesign --force --sign - "$APP_STAGE/Contents/MacOS/${CLI_BIN}"
    codesign --force --sign - "$APP_STAGE"
    codesign --verify --strict "$APP_STAGE"

    mv "$APP_STAGE" "dist/${APP_NAME}.app"
fi
