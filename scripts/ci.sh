#!/usr/bin/env bash
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"

preset="${CI_PRESET:-ci}"

base="${BASE_REF:-}"
if [ -z "$base" ]; then
    if git rev-parse --verify origin/main >/dev/null 2>&1; then
        base=origin/main
    elif git rev-parse --verify HEAD >/dev/null 2>&1; then
        base=$(git rev-list --max-parents=0 HEAD)
    fi
fi

changed_cpp() {
    if [ -n "$base" ]; then
        git diff --name-only --diff-filter=ACMR "$base" -- \
            '*.cpp' '*.cc' '*.cxx' '*.hpp' '*.h'
    fi
    git ls-files --others --exclude-standard -- \
        '*.cpp' '*.cc' '*.cxx' '*.hpp' '*.h'
}

files=$(changed_cpp | sort -u)
tidy_files=$(printf '%s\n' "$files" | grep -E '\.(cpp|cc|cxx)$' || true)

if [ -n "$files" ]; then
    printf '%s\n' "$files" | xargs clang-format --dry-run --Werror
fi

cmake --preset "$preset"
cmake --build --preset "$preset" -j "${JOBS:-$(nproc 2>/dev/null || sysctl -n hw.ncpu)}"
ctest --preset "$preset" --output-on-failure

if [ -z "${SKIP_TIDY:-}" ] && [ -n "$tidy_files" ]; then
    printf '%s\n' "$tidy_files" | xargs clang-tidy -p "build/$preset" --warnings-as-errors='*'
fi
