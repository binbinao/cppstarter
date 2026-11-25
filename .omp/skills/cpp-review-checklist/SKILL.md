---
name: cpp-review-checklist
description: C++ review checklist for ownership, lifetime, exception safety, concurrency, and ABI.
---

# C++ review checklist

For each finding: severity, `file:line`, evidence, minimal fix.

- Ownership: no owning raw pointers; Rule of Zero/Five is correct.
- Lifetime: `string_view`, `span`, and reference captures do not outlive owners.
- Bounds: no unchecked indexing; prove the invariant or use `.at()`/`span`.
- Exceptions: destructors are `noexcept`; mutation preserves the strong guarantee.
- Concurrency: no detached threads; shared state is locked or immutable.
- ABI: no STL types across shared-library boundaries.
- Tests: the bug fix has a regression test; edge cases are covered.
- Build: no new warnings; build commands unchanged unless justified.

Skip style issues that clang-format owns.
