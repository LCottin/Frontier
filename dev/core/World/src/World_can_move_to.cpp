#include "World.hpp"

bool World::canMoveTo(const position_t &position) const noexcept
{
    bool canMove;

    if (_IsPositionInside(position) == false)
    {
        canMove = false;
    }
    else
    {
        const Terrain cell = getCell(position);
        canMove            = _IsCellWalkable(cell);
    }

    return canMove;
}
