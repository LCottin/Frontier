#ifndef __MOVEMENT_SYSTEM_HPP__
#define __MOVEMENT_SYSTEM_HPP__

#include "Survivor.hpp"
#include "World.hpp"

namespace frontier::core::movement_system
{
    namespace survivor = frontier::core::survivor;
    namespace world    = frontier::core::world;

    enum class Direction: std::uint8_t
    {
        NORTH,
        SOUTH,
        EAST,
        WEST
    };

    class MovementSystem
    {
        public:
            bool tryMove(
                survivor::Survivor     &survivor,
                Direction               direction,
                const world::World     &world)         const;
    };
}

#endif /* __MOVEMENT_SYSTEM_HPP__ */
