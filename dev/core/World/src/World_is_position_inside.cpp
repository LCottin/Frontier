#include "World.hpp"

namespace frontier::core::world
{
    bool World::_IsPositionInside(
        const std::size_t row,
        const std::size_t line) const noexcept
    {
        return ((row < _WorldConfig.width) && (line < _WorldConfig.height));
    }


    bool World::_IsPositionInside(const survivor::position_t &position) const noexcept
    {
        return _IsPositionInside(position.x, position.y);
    }
}
