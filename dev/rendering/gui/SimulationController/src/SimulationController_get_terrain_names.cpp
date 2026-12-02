#include "SimulationController.hpp"

#include <cstdint>

#include <godot_cpp/variant/string.hpp>

namespace frontier::rendering::gui::simulation_controller
{
    using namespace frontier::core::terrain;

    godot::PackedStringArray SimulationController::_GetTerrainNames(void) const
    {
        godot::PackedStringArray names;

        for (const TerrainInfo &info : terrain_info)
        {
            names.push_back(godot::String::utf8(
                    info.name.data(),
                    static_cast<std::int64_t>(info.name.size())));
        }

        return names;
    }
}
