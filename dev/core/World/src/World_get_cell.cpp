#include "World.hpp"

#include <stdexcept>

Terrain World::getCell(
    const std::size_t row,
    const std::size_t line) const
{
    if (_IsPositionInside(row, line) == false)
    {
        throw std::out_of_range("World coordinate out of range");
    }

    return _Cells[line * _Width + row];
}


Terrain World::getCell(const position_t &position) const
{
    return getCell(position.x, position.y);
}
