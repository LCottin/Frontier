# Frontier

Frontier is a C++20 simulation project with a deterministic core, a headless terminal application, and a Godot GUI.

## Documentation

- [Architecture](docs/architecture.md): subsystem map, ownership, data flow, and rendering boundaries.
- [Development guide](docs/development.md): setup, build, test, lint, coverage, and contribution workflow.
- [Copilot instructions](docs/copilot-instructions.md): repository conventions for Copilot and coding agents.
- [AGENTS.md](docs/AGENTS.md): operating instructions for automated contributors.

## Source layout

```text
dev/core/                 C++ simulation components
  Cell/                   Terrain cell and contained resources
  CommandSystem/          Command parsing and execution helpers
  Inventory/             Survivor resource inventory
  MovementSystem/        Continuous and collision-aware movement
  NeedsSystem/           Survivor needs and health updates
  Resource/              Resource types and metadata
  ResourceSystem/        Gather and drop operations
  Simulation/            World-facing simulation facade
  Survivor/              Survivor state and actions
  Terrain/               Terrain definitions
  Time/                  Simulation ticks
  World/                 World grid, terrain generation, and collision queries
dev/applications/         Headless executable
dev/rendering/
  headless/               Terminal renderer
  gui/                    Godot bindings and GDScript project
integration/              Cross-component integration tests
scripts/                  Dependency installation and quality scripts
```

Each core component generally contains `inc/`, `src/`, `tests/`, and a component `CMakeLists.txt`. Source implementations use one-operation-per-file naming such as `Survivor_take_damage.cpp`.

## Quick start

Install dependencies on Ubuntu/Linux:

```bash
sudo make install_dependencies
make build_headless
make run
```

Build and run unit tests:

```bash
make build_unit_tests
make run_unit_tests
```

Run integration tests:

```bash
make build_integration_tests
make run_integration_tests
```

Build the GUI library:

```bash
make build_gui_linux
# Windows cross-build:
make build_gui
```

All CMake presets are listed in [CMakePresets.json](CMakePresets.json). Build output is written below `build/`, which is generated and must not be committed.

## Headless controls

The terminal application uses:

- `z` move north
- `s` move south
- `q` move west
- `d` move east
- `g` gather resources
- `p` drop resources
- `n` advance simulation
- `r` refresh the frame
- `x` exit
