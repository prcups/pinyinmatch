# Repository Guidelines

## Project Structure & Module Organization

This repository is a small Qt 6/C++17 pinyin-matching project. `pinyinmatch.h` declares the `PinyinMatch` API, while `pinyinmatch.cpp` queries single-character pronunciations from the system libpinyin data and implements recursive matching. `test.cpp` contains the command-line test harness and executable entry point. Build configuration lives in the root `CMakeLists.txt`. Keep generated files in `build/`, outside the source tree.

## Build, Test, and Development Commands

Qt 6, libpinyin, pkg-config, CMake 3.16+, and a C++17 compiler are required.

```sh
cmake -S . -B build
cmake --build build
./build/pinyinmatch
ctest --test-dir build --output-on-failure
cmake --install build --prefix ./stage
```

The first command configures the project and locates Qt 6 Core plus libpinyin. The second compiles the executable. Run the executable directly or use CTest to exercise all matching cases. The optional install command stages the binary under `stage/bin/`.

## Coding Style & Naming Conventions

Use four-space indentation and the brace style already present in the C++ files. Keep headers protected by include guards and include the matching project header before Qt headers. Follow existing names: PascalCase for types (`PinyinMatch`), the established `MatchStr` spelling for the public API, and lower camel case for local variables (`correspondPinyinList`). Prefer Qt types (`QStringView`, `QFile`, `QMultiHash`) where they integrate with the existing API. No formatter or linter is configured, so keep diffs focused and match surrounding code.

## Testing Guidelines

There is no dedicated unit-test framework or coverage threshold. Add focused table-driven cases to `test.cpp` for mixed Hanzi, initials, full pinyin, empty input, unmatched input, and polyphonic characters. Each behavioral change should include a reproducing case and should leave both `./build/pinyinmatch` and CTest passing. If the suite grows, split tests into separate executables registered with CTest.

## Commit & Pull Request Guidelines

Git history currently contains only `init`, so no established message convention can be inferred. Use short, imperative subjects such as `Handle partial pinyin matches`. Keep commits scoped and include lookup-table changes only when required. Pull requests should explain the matching behavior affected, list commands run, and show representative input/output examples. Link relevant issues; screenshots are unnecessary unless UI behavior is introduced.

## System Data

Pronunciations are queried on demand through libpinyin's token API. Locate system data through libpinyin's `pkgdatadir` metadata; do not hard-code distribution-specific paths or add a bundled lookup table.
