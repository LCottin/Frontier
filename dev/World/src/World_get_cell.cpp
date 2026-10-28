#include "World.hpp"

#include <stdexcept>

Terrain World::getCell(
    const std::size_t row,
    const std::size_t line) const
{
    if ((row >= _Width) || (line >= _Height))
    {
        throw std::out_of_range("World coordinate out of range");
    }

    return _Cells[line * _Width + row];
}
