#include "MovementSystem.hpp"

namespace frontier::core::movement_system
{
    using survivor::Survivor;
    using survivor::position_t;

    using world::World;

    bool MovementSystem::tryMove(
        Survivor     &survivor,
        Direction     direction,
        const World  &world)         const
    {
        bool       survivorCanMove   = false;
        position_t destination       = survivor.getPosition();

        switch (direction)
        {
            case Direction::NORTH:
                if (destination.y > 0)
                {
                    destination.y   -= 1U;
                    survivorCanMove  = true;
                }
                break;

            case Direction::SOUTH:
                if (destination.y < (world.getHeight() - 1U))
                {
                    destination.y   += 1U;
                    survivorCanMove  = true;
                }
                break;

            case Direction::EAST:
                if (destination.x < (world.getWidth() - 1U))
                {
                    destination.x   += 1U;
                    survivorCanMove  = true;
                }
                break;

            case Direction::WEST:
                if (destination.x > 0)
                {
                    destination.x   -= 1U;
                    survivorCanMove  = true;
                }
                break;
        }

        const bool canMoveToDestination = world.canMoveTo(destination);
        if ((survivorCanMove == true) && (canMoveToDestination == true))
        {
            survivor.moveTo(destination);
        }

        return ((survivorCanMove == true) && (canMoveToDestination == true));
    }
}
