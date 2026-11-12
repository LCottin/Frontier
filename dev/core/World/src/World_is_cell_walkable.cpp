#include "World.hpp"

namespace frontier::core::world
{
    bool World::_IsCellWalkable(const terrain::Terrain cell) const noexcept
    {
        return (cell != terrain::Terrain::WATER);
    }
}
