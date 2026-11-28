#!/usr/bin/env bash
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"

if ! command -v clang-tidy >/dev/null 2>&1 && command -v brew >/dev/null 2>&1; then
    PATH="$(brew --prefix llvm)/bin:$PATH"
fi

cmake --preset ci
files=$(git ls-files -- '*.cpp' '*.cc' '*.cxx' | grep -v '^tests/consumer/' || true)
if [ -z "$files" ]; then
    exit 0
fi
printf '%s\n' "$files" | xargs clang-tidy -p build/ci --warnings-as-errors='*'
