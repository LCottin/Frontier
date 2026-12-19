# Architecture

## Overview

Frontier separates domain logic from presentation. Core simulation code should not depend on terminal or Godot APIs.

```text
World / Terrain / Cell
        +
Survivor + Inventory
        |
        v
Needs / Movement / Resource systems
        |
        v
Simulation facade
        |
        +--> TerminalRenderer --> terminal application
        +--> Godot SimulationController / Binding --> Godot project
```

## Core components

### `Simulation`

`frontier::core::simulation::Simulation` is the main facade for applications and tests. It owns the world, survivor collection, tick state, needs, movement, and resource systems. It provides snapshot and query APIs, movement intents, gathering/dropping, and updates.

### `World`

`World` owns the generated grid of `Cell` values and the `WorldConfig` seed and dimensions. It answers bounds and collision queries and exposes cells for simulation systems.

### `Survivor`

`Survivor` owns identity, tile and precise positions, satiety, health, and inventory. It exposes snapshots and mutation operations. Precise positions use subcell units (`SUBCELL_PER_CELL = 1000`).

### `Inventory`

`Inventory` stores resource stacks and validates capacity. Resource metadata and stack limits come from `Resource`.

### `MovementSystem`

`MovementSystem` advances survivors using precise subcell positions, checks occupancy, and slides along blocked axes. Direction and step constants live in `MovementSystem.hpp`.

### `NeedsSystem`

`NeedsSystem` processes survivor creation/removal and periodic need updates.

### `ResourceSystem`

`ResourceSystem` implements resource gathering and dropping for the simulation.

### `Time`

`Time` owns the tick counter and advances the simulation clock.

### `CommandSystem`

`CommandSystem` parses or executes commands represented by the core command model. The headless application currently also handles keyboard input directly.

## Rendering boundaries

### Terminal

`TerminalRenderer` consumes the public `Simulation` API and writes text to an `std::ostream`. It must not mutate simulation state.

### Godot GUI

The GUI has two C++ layers:

- `SimulationController` adapts core simulation behavior to rendering/controller operations.
- `Binding` registers C++ types and methods with godot-cpp.

The Godot project is under `dev/rendering/gui/godot/`. Its GDScript files use the C++ bindings and should keep UI interaction separate from core simulation logic.

## Testing boundaries

- Component tests live beside their component under `dev/core/<Component>/tests/`.
- Cross-component scenarios live under `integration/`.
- Tests are labeled `unit` or `integration` in CMake and selected by the corresponding CTest preset.
- Tests should target public behavior and public APIs unless private behavior is intentionally part of the component contract.
