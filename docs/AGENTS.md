# AGENTS.md

This file provides repository-wide instructions for automated coding agents.

## First read

- [README.md](../README.md) for project entry points.
- [architecture.md](architecture.md) for subsystem boundaries.
- [development.md](development.md) for build and test procedures.
- [copilot-instructions.md](copilot-instructions.md) for repository conventions.

## Operating rules

1. Make surgical changes. Preserve public behavior unless the task explicitly changes it.
2. Keep core simulation code independent of terminal and Godot rendering APIs.
3. Use C++20 and the existing component namespaces.
4. Put declarations in `inc/`, implementations in `src/`, and tests in `tests/`.
5. Update CMake lists and test lists when adding or removing source or test files.
6. Prefer existing helpers and patterns; do not introduce a parallel architecture.
7. Do not edit or commit generated `build/`, `.godot/`, fetched dependencies, or copied GUI binaries.
8. Validate with the smallest relevant CMake preset or Make target before broader tests.

## Preferred validation

For a core change:

```bash
make build_unit_tests
make run_unit_tests
make build_integration_tests
make run_integration_tests
```

For headless changes:

```bash
make build_headless
make run
```

For C++ quality checks:

```bash
make lint
```

For GUI changes:

```bash
make build_gui_linux
```
