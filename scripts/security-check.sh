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

# 2. Run gitleaks if installed
if command -v gitleaks >/dev/null 2>&1; then
    gitleaks detect --no-git --source . --config .gitleaks.toml --redact >/dev/null
    echo "OK: gitleaks clean"
else
    echo "WARN: gitleaks not installed (skipping secret scan)"
fi
