---
name: cpp-clangd-index
description: Rebuild and verify the clangd index when navigation or diagnostics are stale.
---

# clangd index

1. `cmake --preset dev`
2. `jq -e 'length > 0' build/dev/compile_commands.json`
3. `lsp` tool: `action=status`; expect `clangd` for C++ files.
4. `lsp` tool: `action=definition, file=src/greeter.cpp, line=6, symbol=greeting`
5. If stale: `lsp` `action=reload, file="*"`, then `cmake --fresh --preset dev`.

Report the server name, database path, and the resolved definition target.
