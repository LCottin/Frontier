#include "SimulationController.hpp"

#include <godot_cpp/variant/dictionary.hpp>

namespace frontier::rendering::gui::simulation_controller
{
    godot::Dictionary SimulationController::getSnapshot(void) const
    {
        godot::Dictionary godot_snapshot;

        const simulation::simulation_snapshot_t snapshot = _Simulation.getSnapshot();
        godot_snapshot["tick"]         = static_cast<std::int64_t>(snapshot.tick);
        godot_snapshot["nb_survivors"] = static_cast<std::int64_t>(snapshot.survivors_snapshot.size());

        for (std::size_t idx = 0; idx < snapshot.survivors_snapshot.size(); idx++)
        {
            godot::Dictionary godot_survivor_snapshot;

            const survivor::snapshot_t &survivor_snapshot = snapshot.survivors_snapshot[idx];

            godot_survivor_snapshot["id"]         = survivor_snapshot.id;
            godot_survivor_snapshot["health"]     = survivor_snapshot.health;
            godot_survivor_snapshot["satiety"]    = survivor_snapshot.satiety;
            godot_survivor_snapshot["position_x"] = godot::Vector2(
                survivor_snapshot.position.x,
                survivor_snapshot.position.y);

            godot_snapshot[idx] = godot_survivor_snapshot;
        }

        return godot_snapshot;
    }
}
