#include "World.hpp"

bool World::_IsPositionInside(
    const std::size_t row,
    const std::size_t line) const noexcept
{
    return ((row < _Width) && (line < _Height));
}


bool World::_IsPositionInside(const position_t &position) const noexcept
{
    return _IsPositionInside(position.x, position.y);
}
