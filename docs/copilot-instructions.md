# Copilot project instructions

For repository-wide project context, read:

- [README.md](../README.md)
- [Architecture](architecture.md)
- [Development guide](development.md)
- [AGENTS.md](AGENTS.md)

## Project

- Frontier is a C++20 simulation project using CMake.
- The main implementation is under `dev/core/`.
- Rendering code is under `dev/rendering/`; the headless application is under `dev/applications/`.
- Unit and integration tests use GoogleTest.

## Build and test

- Configure and build with CMake presets; do not add ad-hoc build files.
- Main commands:
  - `make build_unit_tests`
  - `make run_unit_tests`
  - `make build_integration_tests`
  - `make run_integration_tests`
  - `make build_headless`
  - `make lint`
- Build presets and test labels are defined in `CMakePresets.json`.

## C++ conventions

- Follow the existing namespace style under `frontier::core::<component>`.
- Keep public declarations in `inc/` and implementations in `src/`.
- Prefer `noexcept` for operations that do not throw, matching existing APIs.
- Preserve CMake component structure: update the component `CMakeLists.txt` when source or test files are added.
- CMake tests register through GoogleTest and usually use a separate `CMakeLists.txt` per test suite.
- The project enables strict warnings, including conversion and old-style-cast warnings.

## Change workflow

- Make surgical changes and preserve existing behavior.
- Add or update focused GoogleTest coverage when behavior changes.
- Build and run the smallest relevant test suite for the change.
- Do not modify generated build directories or third-party fetched dependencies.
