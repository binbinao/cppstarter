#!/usr/bin/env bash
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"

cmake --preset dev
cmake --build --preset dev -j "${JOBS:-$(nproc 2>/dev/null || sysctl -n hw.ncpu)}"
