#include "World.hpp"

namespace frontier::core::world
{
    std::size_t World::getWidth(void) const noexcept
    {
        return _WorldConfig.width;
    }
}
