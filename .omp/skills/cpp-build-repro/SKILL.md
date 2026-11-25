---
name: cpp-build-repro
description: Reproduce a C++ build or test failure from a clean configure and capture the first real error.
---

# Build repro

1. `cmake --fresh --preset dev`
2. `cmake --build --preset dev -j1 2>&1 | tee /tmp/cpp-build.log`
3. `ctest --preset dev --output-on-failure 2>&1 | tee /tmp/cpp-test.log`
4. Report the exact command, the first `error:` or `undefined reference`, the target, and `file:line`.

Rules:

- Do not edit code before reproducing.
- Quote the first error; do not paraphrase.
- If configure fails, read `build/dev/CMakeFiles/CMakeConfigureLog.yaml`.
