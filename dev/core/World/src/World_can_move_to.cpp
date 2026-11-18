#include "World.hpp"

namespace frontier::core::world
{
    bool World::canMoveTo(const survivor::position_t &position) const noexcept
    {
        bool canMove;

        if (_IsPositionInside(position) == false)
        {
            canMove = false;
        }
        else
        {
            const terrain::Terrain cell = getCell(position);
            canMove                     = _IsCellWalkable(cell);
        }

        return canMove;
    }
}
