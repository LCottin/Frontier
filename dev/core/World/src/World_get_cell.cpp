#include "World.hpp"

#include <stdexcept>
#include <utility>

namespace frontier::core::world
{
    const cell::Cell &World::getCell(
        const std::size_t row,
        const std::size_t line) const
    {
        if (_IsPositionInside(row, line) == false)
        {
            throw std::out_of_range("World coordinate out of range");
        }

        return _Cells[line * _WorldConfig.width + row];
    }


    const cell::Cell &World::getCell(const survivor::position_t &position) const
    {
        return getCell(position.x, position.y);
    }


    cell::Cell &World::getCell(
        const std::size_t row,
        const std::size_t line)
    {
        return const_cast<cell::Cell &>(std::as_const(*this).getCell(row, line));
    }


    cell::Cell &World::getCell(const survivor::position_t &position)
    {
        return const_cast<cell::Cell &>(std::as_const(*this).getCell(position));
    }
}
