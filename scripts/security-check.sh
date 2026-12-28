#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

# 1. Ban `std.Unsafe` / `unsafe` blocks outside ffi/
BAD_UNSAFE="$(grep -rnE '\bstd\.Unsafe\b|\bunsafe\s*\{' pkg apps 2>/dev/null | grep -v '/ffi/' || true)"
if [[ -n "$BAD_UNSAFE" ]]; then
    echo "FAIL: unsafe usage found outside ffi/:" >&2
    echo "$BAD_UNSAFE" >&2
    exit 1
fi
echo "OK: zero unsafe outside ffi/"

# 2. Enforce zero Swift / Objective-C files inside pkg/ and apps/ (BloodSwiftKit owns native SwiftUI)
NATIVE_FILES="$(find pkg apps -type f \( -name '*.swift' -o -name '*.m' -o -name '*.mm' \) 2>/dev/null || true)"
if [[ -n "$NATIVE_FILES" ]]; then
    echo "FAIL: Swift/Objective-C files found in pkg/ or apps/:" >&2
    echo "$NATIVE_FILES" >&2
    exit 1
fi
echo "OK: zero Swift/Objective-C files (100% pure Blood)"

# 3. Run gitleaks if installed
if command -v gitleaks >/dev/null 2>&1; then
    gitleaks detect --no-git --source . --config .gitleaks.toml --redact >/dev/null
    echo "OK: gitleaks clean"
else
    echo "WARN: gitleaks not installed (skipping secret scan)"
fi
