
## 1. One clock: movement now happens in `Simulation::update()`

- `Simulation::setMoveIntent(id, direction)` stores a persistent move order
  (returns false for an unknown survivor). It never moves the survivor.
- `Simulation::clearMoveIntent(id)` removes it.
- `Simulation::update()` now applies the intents first (one step per update),
  then time, needs and dead-survivor removal.
- Intents live in a `std::map` (ordered by id): deterministic order, same result
  on Windows cross-build and Linux CI.
- Dead survivors lose their intent in `_RemoveDeadSurvivors()`.
- `tryMoveSurvivor()` is unchanged (still used by tests and the old controller API).

Controller (Godot API):
- `startMoveSurvivor(survivor_id, direction)` -> bool, direction 0 N / 1 E / 2 S / 3 W
  (explicit mapping, validated, int64 range-checked).
- `stopMoveSurvivor(survivor_id)`.
- Old `moveSurvivorUp/Down/Left/Right` are kept but marked deprecated: delete them
  (4 files + bindings + CMake lines) once `MovementInput.gd` uses the new calls.

## 2. Fixes

- `Simulation.cpp`: survivor ids came from a file-level `static` counter shared by
  every Simulation in the process, so a second Simulation (restart, mode switch, tests
  in one process) continued the numbering. It is now `_NextSurvivorId`, per simulation.
  (The existing constructor test expects ids 0..n-1; it only passes today because
  gtest_discover_tests runs each test in its own process.)
- `getSurvivorInventory` / `getSurvivorTileResources` (controller): the core throws
  `std::out_of_range` for an unknown id, and that exception would cross the GDExtension
  boundary (crash) as soon as the selected survivor dies. They now return an empty array.
- `CommandSystem_apply.cpp` uses `std::min` without `#include <algorithm>`: added.
- `CommandSystem.hpp`: wrong closing comment on the include guard.

## 4. Godot side (not in the archive, adapt to your scripts)

MovementInput.gd: send a command only when the held direction changes.

```gdscript
var last_direction := -1

func _process(_delta: float) -> void:
    var id: int = selection.selected_id
    if id < 0:
        return
    var direction := _current_direction()
    if direction == last_direction:
        return
    last_direction = direction
    if direction == -1:
        sim.stopMoveSurvivor(id)
    else:
        sim.startMoveSurvivor(id, direction)

func _current_direction() -> int:
    if Input.is_action_pressed("ui_up"):    return 0
    if Input.is_action_pressed("ui_right"): return 1
    if Input.is_action_pressed("ui_down"):  return 2
    if Input.is_action_pressed("ui_left"):  return 3
    return -1
```

Main.gd: fixed tick, the update button only steps while paused.

```gdscript
const TICK_DURATION := 0.1
const MAX_TICKS_PER_FRAME := 5
var accumulator := 0.0
var paused := false
var speed := 1.0

func _process(delta: float) -> void:
    if not paused:
        accumulator += delta * speed
        var ticks := 0
        while accumulator >= TICK_DURATION and ticks < MAX_TICKS_PER_FRAME:
            sim.update()
            accumulator -= TICK_DURATION
            ticks += 1
        if ticks == MAX_TICKS_PER_FRAME:
            accumulator = 0.0
    var snapshot: Dictionary = sim.getSnapshot()
    render(snapshot, accumulator / TICK_DURATION)

func _on_update_button_pressed() -> void:
    if paused:
        sim.update()
```

When the selection changes while a key is held, call `stopMoveSurvivor(old_id)` first.

## 5. Left alone on purpose (your call)

- `SimulationController.cpp` creates 2 survivors with a literal `2`; `constants::SURVIVOR_NB`
  (1) is unused.
- Gather/drop still run immediately through `CommandSystem::execute()` and return a
  `CommandResult` (useful for UI feedback). Movement intents bypass `CommandSystem`
  because `CommandResult::moved` is a resource quantity. If the AI must use the same
  interface for movement, add Start/Stop move commands and a result type that fits.
- Smooth interpolation needs `previous_position` in `survivor::snapshot_t` (Survivor module,
  not in the archive).
- Header guards like `__SIMULATION_HPP__` use reserved identifiers (double underscore).
- `namespace simulation = ...` aliases declared in public headers leak into every includer.
- Tests mutate the world with `const_cast` on `getWorld()` and search up to 1000 seeds for a
  walkable cell: a test-only way to build a world would be simpler.
