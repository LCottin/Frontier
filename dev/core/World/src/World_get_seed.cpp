#include "World.hpp"

namespace frontier::core::world
{
    seed_t World::getSeed(void) const noexcept
    {
        return _WorldConfig.seed;
    }
}
