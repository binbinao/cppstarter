#!/usr/bin/env bash
set -euo pipefail

bin="${1:?usage: cli_test.sh <cppstarter>}"
fail() { printf 'cli_test: %s\n' "$*" >&2; exit 1; }

out=$("$bin" Ada) || fail "greet exited non-zero"
[ "$out" = "Hello, Ada!" ] || fail "greet output: $out"

out=$("$bin" --help) || fail "help exited non-zero"
[[ "$out" == *"Usage: cppstarter <name>"* ]] || fail "help output: $out"

out=$("$bin" --version) || fail "version exited non-zero"
[[ "$out" == "cppstarter 0.1.0" ]] || fail "version output: $out"

set +e
err=$("$bin" 2>&1 >/dev/null)
rc=$?
set -e
[ "$rc" -eq 2 ] || fail "missing name exit: $rc"
[[ "$err" == *"expected exactly one name"* ]] || fail "missing name stderr: $err"

out=$("$bin" "") || fail "empty name exited non-zero"
[ "$out" = "Hello, !" ] || fail "empty name output: $out"
