# C++ hard rules

- Standard is C++20. No compiler-specific extensions.
- Build and test only through `scripts/build.sh`, `scripts/test.sh`, `scripts/ci.sh`. Do not invent build flags.
- Run `scripts/ci.sh` before every commit. A commit without green CI output is invalid.
- Never edit `build/`, generated files, or vendored third-party code.
- Add a dependency only with an explicit, pinned revision (`FetchContent GIT_TAG` or vcpkg manifest). No ad-hoc clones.
- No owning raw pointers and no naked `new`/`delete`. Use RAII and standard containers.
- `std::string_view`, `std::span`, and references must not outlive their owners. No dangling captures.
- Destructors are `noexcept`; mutating operations document their exception guarantee.
- No detached threads. Shared mutable state needs a lock or an explicit single-owner design.
- Public shared-library APIs use a C ABI or pimpl; never pass STL types across the ABI boundary.
- Every bug fix includes a regression test.
- Never push directly to `main`. Work on a branch, open a pull request, and let CI gate it.
- Never use `git push --no-verify`; remote `main` requires a pull request and green CI.
- Never run `git reset --hard`, `git push --force`, or `rm -rf` without explicit approval.
