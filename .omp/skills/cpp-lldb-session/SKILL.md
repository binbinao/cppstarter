---
name: cpp-lldb-session
description: Drive an lldb-dap session through the omp debug tool to inspect a crash or wrong value.
---

# lldb session

1. Build with `scripts/build.sh` (debug symbols, no optimization).
2. `debug action=launch program=build/dev/tests/cppstarter_tests adapter=lldb-dap args=["--gtest_filter=Suite.Test"]`
3. `debug action=set_breakpoint file=src/greeter.cpp line=6`
4. `debug action=continue`
5. `debug action=stack_trace`, `action=variables`, `action=evaluate expression=...`
6. `debug action=terminate`

Report the breakpoint hit, frame, variable values, and the smallest code path that explains the bug.
