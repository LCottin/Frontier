#ifndef __MOVEMENT_SYSTEM_HPP__
#define __MOVEMENT_SYSTEM_HPP__

#include <cstdint>

#include "Survivor.hpp"
#include "World.hpp"

enum class Direction : std::uint8_t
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
            Survivor        &survivor,
            Direction        direction,
            const World     &world)         const;

    private:
};

#endif /* __MOVEMENT_SYSTEM_HPP__ */
