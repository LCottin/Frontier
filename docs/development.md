# Development guide

## Requirements

The main supported build environment is Ubuntu/Linux. The CI environment is Ubuntu 24.04, with:

- CMake 3.25 or newer
- C++20 compiler
- GCC/G++ 14
- Ninja
- ccache
- GoogleTest
- clang-tidy 18
- gcovr 8.8
- MinGW-w64 for Windows cross-builds

Run `sudo make install_dependencies` to install the Ubuntu packages used by CI. GoogleTest may already be available through the package manager or fetched by CMake when tests are enabled.

## CMake and presets

The root `CMakeLists.txt` sets C++20, strict warning flags, and platform options. CMake presets in `CMakePresets.json` configure separate build directories:

| Preset | Purpose |
| --- | --- |
| `headless` | Terminal application |
| `unit_tests` | Unit test executables |
| `integration_tests` | Cross-component tests |
| `gui_linux` | Linux Godot extension |
| `gui` | Windows Godot extension cross-build |
| `all` | Application and test targets |
| `coverage` | Unit and integration coverage build |
| `lint` | Compile database for clang-tidy |

Common Make targets delegate to these presets.

## Build

```bash
make prepare
make build_headless
make build_unit_tests
make build_integration_tests
make build_all
make build_gui_linux
```

Use `cmake --workflow --preset <preset>` directly only when the matching Make target is insufficient.

## Test

```bash
make run_unit_tests
make run_integration_tests
make run_all_tests
make run_failed_tests
```

CTest labels ensure unit and integration suites can run independently.

When adding a component test:

1. Create a test directory beside existing tests.
2. Add the test source and optional scenario-header file.
3. Add a `CMakeLists.txt` for the executable.
4. Register the executable with `gtest_discover_tests`.
5. Use the `unit` or `integration` label through the enclosing preset structure.
6. Add the test directory name to the component test list.

## Quality checks

Run clang-tidy:

```bash
make lint
```

Generate coverage:

```bash
make check_coverage
```

Coverage output is written below `build/coverage/coverage-report/`.

## Source conventions

- Public headers belong in `inc/`.
- Implementations belong in `src/`.
- Component tests belong in `tests/`.
- A component source file should usually represent one public operation.
- Follow existing `frontier::core::<component>` namespaces.
- Preserve `noexcept` where operations cannot throw.
- Avoid old-style casts and preserve the strict conversion warnings.
- Do not commit `build/`, fetched dependencies, `.godot/`, generated binaries, or editor caches.
- Update component CMake lists when adding/removing source or test files.

## Pull request workflow

Before opening a change:

1. Read the relevant component header and tests.
2. Add focused tests for behavior changes.
3. Build the smallest relevant preset.
4. Run unit or integration tests that cover the change.
5. Run lint for C++ changes when practical.
6. Confirm that unrelated generated files are not included in the diff.
