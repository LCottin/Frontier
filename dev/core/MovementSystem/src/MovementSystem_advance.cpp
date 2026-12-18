#include "MovementSystem.hpp"

namespace frontier::core::movement_system
{
    using survivor::Survivor;
    using survivor::precise_position_t;

    using namespace std;

    bool MovementSystem::advance(
        Survivor            &survivor,
        const Direction      direction,
        const world::World  &world) const
    {
        int32_t stepX = 0;
        int32_t stepY = 0;

        switch (direction)
        {
            case Direction::NORTH:      stepY = -1;               break;
            case Direction::SOUTH:      stepY =  1;               break;
            case Direction::EAST:       stepX =  1;               break;
            case Direction::WEST:       stepX = -1;               break;
            case Direction::NORTH_EAST: stepX =  1; stepY = -1;   break;
            case Direction::NORTH_WEST: stepX = -1; stepY = -1;   break;
            case Direction::SOUTH_EAST: stepX =  1; stepY =  1;   break;
            case Direction::SOUTH_WEST: stepX = -1; stepY =  1;   break;
        }

        const bool    isDiagonal = ((stepX != 0) && (stepY != 0));
        const int32_t length     = isDiagonal ? constants::DIAGONAL_STEP : constants::STRAIGHT_STEP;

        precise_position_t position = survivor.getPrecisePosition();
        bool               moved    = false;

        /* One axis at a time: when one is blocked the other still moves (sliding along walls) */
        if (stepX != 0)
        {
            moved = _MoveAlongAxis(position, true, stepX * length, world) || moved;
        }

        if (stepY != 0)
        {
            moved = _MoveAlongAxis(position, false, stepY * length, world) || moved;
        }

        if (moved == true)
        {
            survivor.moveToPrecise(position);
        }

        return moved;
    }
}
