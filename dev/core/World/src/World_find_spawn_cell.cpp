#include "World.hpp"

#include <optional>

namespace frontier::core::world
{
    std::optional<survivor::position_t> World::findSpawnCell(void) const noexcept
    {
        if (auto grass = _FindNearestCell(terrain::Terrain::GRASS))
        {
            return grass;
        }

        return _FindNearestCell(terrain::Terrain::FOREST);
    }
}
