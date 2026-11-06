#include "World.hpp"

bool World::_IsCellWalkable(const Terrain cell) const noexcept
{
    return cell != Terrain::WATER;
}
