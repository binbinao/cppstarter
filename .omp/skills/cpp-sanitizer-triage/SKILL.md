---
name: cpp-sanitizer-triage
description: Triage ASan, UBSan, or TSan reports into a minimal reproduction and root cause.
---

# Sanitizer triage

1. Reproduce: `ctest --preset dev -R <test> --output-on-failure`
2. ASan detail: `ASAN_OPTIONS=abort_on_error=1:symbolize=1 ctest --preset dev -R <test>`
3. Race check: `ctest --preset tsan -R <test> --output-on-failure`
4. Classify: use-after-free, heap-buffer-overflow, leak, data race, or UB.
5. Minimize to the smallest test or input that still fails.
6. Fix, rerun the same command, and attach the sanitizer summary.

Do not silence a leak with `detect_leaks=0` unless it is proven unrelated.
