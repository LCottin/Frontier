#include "SimulationController.hpp"

#include <cstdint>

#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/vector2.hpp>

namespace frontier::rendering::gui::simulation_controller
{
    godot::Dictionary SimulationController::getWorldConfiguration(void) const
    {
        godot::Dictionary godot_world_config;

        if (_Simulation != nullptr)
        {
            const world::World &world = _Simulation->getWorld();

            godot_world_config["world_seed"]   = static_cast<std::int64_t>(world.getSeed());
            godot_world_config["world_width"]  = static_cast<std::int64_t>(world.getWidth());
            godot_world_config["world_height"] = static_cast<std::int64_t>(world.getHeight());

            godot_world_config["terrain_map"]   = _GetTerrainMap();
            godot_world_config["terrain_names"] = _GetTerrainNames();
        }

        return godot_world_config;
    }
}
