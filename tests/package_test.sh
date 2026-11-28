#!/usr/bin/env bash
set -euo pipefail

source_dir="${1:?usage: package_test.sh <source-dir>}"
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT

cmake -S "$source_dir" -B "$tmp/package-build" -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_TESTING=OFF \
    -DCPPSTARTER_WERROR=ON
cmake --build "$tmp/package-build"
cmake --install "$tmp/package-build" --prefix "$tmp/prefix"

mkdir -p "$tmp/consumer"
cp "$source_dir/tests/consumer/CMakeLists.txt" "$tmp/consumer/CMakeLists.txt"
cp "$source_dir/tests/consumer/main.cpp.in" "$tmp/consumer/main.cpp"
cmake -S "$tmp/consumer" -B "$tmp/consumer-build" -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_PREFIX_PATH="$tmp/prefix"
cmake --build "$tmp/consumer-build"

out="$("$tmp/consumer-build/consumer")"
[ "$out" = "Hello, consumer!" ] || {
    printf 'unexpected consumer output: %s\n' "$out" >&2
    exit 1
}
