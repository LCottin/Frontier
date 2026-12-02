#include "SimulationController.hpp"

#include <cstddef>
#include <cstdint>

namespace frontier::rendering::gui::simulation_controller
{
    godot::PackedByteArray SimulationController::_GetTerrainMap(void) const
    {
        godot::PackedByteArray terrain_map;

        if (_Simulation != nullptr)
        {
            const world::World &world  = _Simulation->getWorld();
            const std::size_t   width  = world.getWidth();
            const std::size_t   height = world.getHeight();

            terrain_map.resize(static_cast<std::int64_t>(width * height));
            std::uint8_t *data = terrain_map.ptrw();

            for (std::size_t y = 0U; y < height; y++)
            {
                for (std::size_t x = 0U; x < width; x++)
                {
                    data[y * width + x] = static_cast<std::uint8_t>(world.getCell(x, y).getTerrain());
                }
            }
        }

        return terrain_map;
    }
}
