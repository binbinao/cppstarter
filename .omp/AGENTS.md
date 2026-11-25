# cppstarter

C++20, CMake + Ninja, GoogleTest + CTest, clangd.

## Commands

- Configure and build: `scripts/build.sh`
- Test: `scripts/test.sh`
- Full gate: `scripts/ci.sh`
- Presets: `dev` (ASan/UBSan), `release`, `tsan`, `ci` (`-Werror`)

## Layout

- `include/cppstarter/` — public headers
- `src/` — implementation
- `tests/` — GoogleTest suites
- `cmake/` — CMake helpers
- `build/dev/compile_commands.json` — clangd database

## Index

`.clangd` points at `build/dev`. If navigation is stale, run the `cpp-clangd-index` skill.

## Review routing

- `cpp-reviewer` and `cpp-build-doctor` should run on the `slow` role once `modelRoles.slow` is configured. Until then they use the default model.

## Constraints

`.omp/RULES.md` is binding. Read it before editing.
