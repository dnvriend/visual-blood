#!/usr/bin/env bash
set -euo pipefail

APP_NAME="${1:?APP_NAME required}"
CLI_BIN="${2:?CLI_BIN required}"
INCLUDE_GUI="${3:-no}"

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

MAX_CLI_BYTES=$((10 * 1024 * 1024))
MAX_GUI_BYTES=$((25 * 1024 * 1024))

verify_binary() {
    local bin="$1"
    local max_bytes="$2"
    local label="$3"

    codesign --verify --strict "$bin"

    local bytes
    bytes="$(stat -f%z "$bin")"
    if (( bytes > max_bytes )); then
        echo "FAIL: ${label} size ${bytes} B exceeds budget ${max_bytes} B" >&2
        exit 1
    fi

    if otool -L "$bin" | grep -E '/opt/homebrew|/usr/local/Cellar'; then
        echo "FAIL: ${label} links a Homebrew runtime dylib (must be self-contained)" >&2
        exit 1
    fi

    echo "OK: ${label} (${bytes} B, signed, zero Homebrew dylibs)"
}

verify_binary "dist/${CLI_BIN}" "$MAX_CLI_BYTES" "CLI (dist/${CLI_BIN})"

# Clean-environment smoke test (no shell env leakage)
SMOKE_OUT="$(env -i PATH=/usr/bin:/bin "./dist/${CLI_BIN}" --version)"
echo "OK: CLI env -i smoke -> ${SMOKE_OUT}"

if [[ "$INCLUDE_GUI" == "yes" ]]; then
    APP_DIR="dist/${APP_NAME}.app"
    codesign --verify --strict "$APP_DIR"
    verify_binary "${APP_DIR}/Contents/MacOS/${CLI_BIN}" "$MAX_GUI_BYTES" "GUI (${APP_DIR})"
fi
