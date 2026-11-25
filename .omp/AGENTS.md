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

- `cpp-reviewer` and `cpp-build-doctor` run on `modelRoles.slow` (`lkeap/deepseek/deepseek-v4-pro:high`).

## Constraints

`.omp/RULES.md` is binding. Read it before editing.

Start omp with the cwd at this repository root. Project agents and skills are discovered cwd-only; launching from a parent directory will not see `.omp/agents` or `.omp/skills`.
