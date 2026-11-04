#include "World.hpp"

bool World::canMoveTo(const position_t &position) const noexcept
{
    bool canMove;

    if ((position.x < 0) || (position.x >= static_cast<int>(_Width))||
        (position.y < 0) || (position.y >= static_cast<int>(_Height)))
    {
        canMove = false;
    }
    else
    {
        const Terrain terrain = getCell(static_cast<std::size_t>(position.y), static_cast<std::size_t>(position.x));
        canMove = (terrain != Terrain::WATER);
    }

    return canMove;
}
