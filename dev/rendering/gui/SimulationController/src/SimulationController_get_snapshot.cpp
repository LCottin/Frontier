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
            const simulation::simulation_snapshot_t snapshot = _Simulation->getSnapshot();

            godot_snapshot["tick"]         = static_cast<std::int64_t>(snapshot.tick);
            godot_snapshot["world_width"]  = static_cast<std::int64_t>(constants::WORLD_WIDTH);
            godot_snapshot["world_height"] = static_cast<std::int64_t>(constants::WORLD_HEIGHT);

            godot::Array godot_terrain;
            const world::World &simulation_world = _Simulation->getWorld();

            for (std::size_t y = 0; y < simulation_world.getHeight(); ++y)
            {
                for (std::size_t x = 0; x < simulation_world.getWidth(); ++x)
                {
                    const auto terrain = simulation_world.getCell(x, y).getTerrain();
                    godot_terrain.push_back(static_cast<std::int64_t>(terrain));
                }
            }

            godot_snapshot["terrain"] = godot_terrain;

            godot::Array godot_survivors;

            for (const survivor::snapshot_t &survivor_snapshot : snapshot.survivors_snapshot)
            {
                godot::Dictionary godot_survivor_snapshot;

                godot_survivor_snapshot["id"]       = static_cast<std::int64_t>(survivor_snapshot.id);
                godot_survivor_snapshot["health"]   = static_cast<std::int64_t>(survivor_snapshot.health);
                godot_survivor_snapshot["satiety"]  = static_cast<std::int64_t>(survivor_snapshot.satiety);
                godot_survivor_snapshot["position"] = godot::Vector2(
                    static_cast<godot::real_t>(survivor_snapshot.position.x),
                    static_cast<godot::real_t>(survivor_snapshot.position.y));

                godot_survivors.push_back(godot_survivor_snapshot);
            }

            godot_snapshot["survivors"] = godot_survivors;
        }

        return godot_snapshot;
    }
}
