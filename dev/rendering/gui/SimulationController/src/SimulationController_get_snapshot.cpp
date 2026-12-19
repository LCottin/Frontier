#include "SimulationController.hpp"

#include <cstdint>

#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/vector2.hpp>

namespace frontier::rendering::gui::simulation_controller
{
    godot::Dictionary SimulationController::getSnapshot(void) const
    {
        godot::Dictionary godot_snapshot;

        if (_Simulation != nullptr)
        {
            godot::Array godot_survivors;
            const simulation::simulation_snapshot_t snapshot = _Simulation->getSnapshot();

            godot_snapshot["tick"] = static_cast<std::int64_t>(snapshot.tick);

            for (const survivor::snapshot_t &survivor_snapshot : snapshot.survivors_snapshot)
            {
                godot::Dictionary godot_survivor_snapshot;

                godot_survivor_snapshot["id"]       = static_cast<std::int64_t>(survivor_snapshot.id);
                godot_survivor_snapshot["health"]   = static_cast<std::int64_t>(survivor_snapshot.health);
                godot_survivor_snapshot["satiety"]  = static_cast<std::int64_t>(survivor_snapshot.satiety);
                godot_survivor_snapshot["position"] = godot::Vector2(
                    static_cast<godot::real_t>(survivor_snapshot.position.x),
                    static_cast<godot::real_t>(survivor_snapshot.position.y));

                constexpr double scale = static_cast<double>(survivor::constants::SUBCELL_PER_CELL);
                godot_survivor_snapshot["precise_position"] = godot::Vector2(
                    static_cast<godot::real_t>((survivor_snapshot.precise_position.x / scale) - 0.5),
                    static_cast<godot::real_t>((survivor_snapshot.precise_position.y / scale) - 0.5));

                godot_survivors.push_back(godot_survivor_snapshot);
            }

            godot_snapshot["survivors"] = godot_survivors;
        }

        return godot_snapshot;
    }
}
