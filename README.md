# cppstarter

A C++20 starter project with a build, test, and CI loop designed for agent-assisted development.

## Requirements

- macOS for local development, Ubuntu 24.04 for CI
- CMake 3.25+, Ninja, ccache
- A C++20 compiler: Apple clang 21 locally, Clang 18 in CI
- LLVM tools for `clang-format`, `clang-tidy`, and `clangd`
- GoogleTest is fetched by CMake at configure time

macOS setup:

```bash
brew install cmake ninja ccache llvm
export PATH="$(brew --prefix llvm)/bin:$PATH"
```

## Build and test

```bash
scripts/build.sh   # configure + build the dev preset (ASan/UBSan)
scripts/test.sh    # run ctest
scripts/ci.sh      # full gate: format check, build, test, clang-tidy
```

## Usage

```bash
./build/dev/cppstarter Ada        # Hello, Ada!
./build/dev/cppstarter --help
./build/dev/cppstarter --version  # cppstarter 0.1.0
```

The command exits `0` on success and `2` on usage errors.

Presets:

| Preset | Purpose |
|---|---|
| `dev` | Debug, ASan/UBSan, compile commands for clangd |
| `release` | RelWithDebInfo |
| `tsan` | Debug with ThreadSanitizer |
| `ci` | Debug, ASan/UBSan, `-Werror` |

## Layout

```text
include/cppstarter/   public headers
src/                  implementation
tests/                GoogleTest suites
cmake/                CMake helpers
scripts/              build, test, and CI entry points
.omp/                 project rules, agents, skills, LSP config
```

## omp integration

Start omp from this directory:

```bash
cd cppstarter
omp
```

Project agents and skills are discovered cwd-only. Launching from a parent directory will not load `.omp/agents` or `.omp/skills`.

- `.omp/RULES.md` is binding: C++20, RAII, no compiler extensions, no direct pushes to `main`.
- `.omp/AGENTS.md` has the command map and layout.
- `cpp-implementer`, `cpp-reviewer`, `cpp-build-doctor`, and `cpp-test-author` are project agents.
- `cpp-build-repro`, `cpp-sanitizer-triage`, `cpp-clangd-index`, `cpp-review-checklist`, and `cpp-lldb-session` are project skills.
- `cpp-reviewer` and `cpp-build-doctor` use `modelRoles.slow`.

## Git workflow

- `main` is protected remotely: a pull request and the `linux`/`macos` status checks are required.
- Work on a branch; run `scripts/ci.sh` before committing.
- Push the branch and open a pull request; merge only after CI is green.
- Never push directly to `main`; never use `--no-verify`; never force-push.

## CI

`.github/workflows/ci.yml` runs:

- Linux: Ubuntu 24.04, Clang 18, build, tests, format and tidy checks on changed files.
- macOS: macOS 15, Apple clang, build and tests.

Pull requests run diff-scoped format and tidy checks. Direct pushes to an unchanged `main` skip those checks because the diff is empty.
