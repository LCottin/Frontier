#include "World.hpp"

namespace frontier::core::world
{
    std::size_t World::getHeight(void) const noexcept
    {
        return _WorldConfig.height;
    }
}
