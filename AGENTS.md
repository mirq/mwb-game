# Agent Guidelines for ACE Amiga Game Development

## Build Commands
- **Build tools**: `sh ./build_ace_tools.sh` (run from repo root)
- **Configure**: `cd game && cmake -B ../build -DCMAKE_TOOLCHAIN_FILE=../AmigaCMakeCrossToolchains/m68k-bartman.cmake -DVSCODE_AMIGA_EXTENSION_PATH=~/.vscode/extensions/bartmanabyss.amiga-debug-1.7.9`
  - **IMPORTANT**: Toolchain file is required for cross-compilation. Use `-DCMAKE_TOOLCHAIN_FILE=../AmigaCMakeCrossToolchains/m68k-bartman.cmake` (or `..\\AmigaCMakeCrossToolchains\\m68k-bartman.cmake` on Windows)
- **Build**: `cmake --build ../build --target showcase.elf -j 6`
- **Output**: Binary at `build/showcase.exe`, resources copied to `build/dist/`

## Code Style
- **License**: Mozilla Public License v2.0 header on all source files
- **Standard**: C11 (`-Wall -Wextra -fomit-frame-pointer`)
- **Naming**: Hungarian notation - `s_p` (static pointer), `p` (pointer), `ub` (UBYTE), `uw` (UWORD), `fn` (function), `g_p` (global pointer)
- **Types**: Use ACE types - `UBYTE`, `UWORD`, `ULONG` instead of stdint equivalents
- **Includes**: ACE headers use angle brackets `<ace/...>`, local headers use quotes `"menu/..."`
- **Header guards**: `#ifndef _SHOWCASE_MODULE_FILE_H_` format with matching `#endif` comment
- **Header sections**: DEFINES, TYPES, GLOBALS, FUNCTIONS, INLINES, MACROS (in order, with comment separators)
- **Functions**: Create/Loop/Destroy pattern for game states (`gs` prefix), void parameter lists use `(void)` not `()`
- **File organization**: Tests in `src/test/`, each test has single `.c` and `.h` file to avoid `.o` collisions
- **Debug**: Use `logBlockBegin()/logBlockEnd()` for debug tracing, `ACE_DEBUG` macro guards debug code
