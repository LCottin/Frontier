#include "MovementSystem.hpp"

namespace frontier::core::movement_system
{
    using survivor::position_t;
    using survivor::precise_position_t;
    using namespace std;

    /* The body is a square of side 2 * BODY_RADIUS: all four corners must be on walkable cells */
    bool MovementSystem::_CanOccupy(
        const precise_position_t &position,
        const world::World       &world) const noexcept
    {
        const int32_t low  = -constants::BODY_RADIUS;
        const int32_t high =  constants::BODY_RADIUS - 1;

        for (const int32_t offsetX : {low, high})
        {
            for (const int32_t offsetY : {low, high})
            {
                const int32_t x = position.x + offsetX;
                const int32_t y = position.y + offsetY;

                if ((x < 0) || (y < 0))
                {
                    return false;
                }

                const position_t cell =
                {
                    static_cast<uint32_t>(x / constants::SUBCELL_PER_CELL),
                    static_cast<uint32_t>(y / constants::SUBCELL_PER_CELL),
                };

                if (world.canMoveTo(cell) == false)
                {
                    return false;
                }
            }
        }

        return true;
    }
}
