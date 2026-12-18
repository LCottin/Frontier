#include "MovementSystem.hpp"

namespace frontier::core::movement_system
{
    using survivor::precise_position_t;

    namespace
    {
        /* Integer division rounded towards minus infinity (the "/" operator rounds towards 0) */
        constexpr std::int32_t floorDiv(const std::int32_t value, const std::int32_t divisor) noexcept
        {
            return (value >= 0) ? (value / divisor) : -((-value + divisor - 1) / divisor);
        }
    }

    /*
     * Moves `position` by `delta` along one axis. If that is blocked, goes as far
     * as the edge of the blocking cell, so the survivor touches the obstacle
     * instead of stopping up to one step before it.
     */
    bool MovementSystem::_MoveAlongAxis(
        precise_position_t  &position,
        const bool           horizontal,
        const std::int32_t   delta,
        const world::World  &world) const noexcept
    {
        precise_position_t candidate = position;
        std::int32_t      &wanted    = horizontal ? candidate.x : candidate.y;
        const std::int32_t current   = horizontal ? position.x  : position.y;

        wanted = current + delta;
        if (_CanOccupy(candidate, world) == true)
        {
            position = candidate;
            return true;
        }

        /* STRAIGHT_STEP <= one cell: the blocking cell is the one holding the leading edge */
        std::int32_t limit;
        if (delta > 0)
        {
            const std::int32_t edgeCell = floorDiv(current + delta + constants::BODY_RADIUS - 1, constants::SUBCELL_PER_CELL);
            limit                       = (edgeCell * constants::SUBCELL_PER_CELL) - constants::BODY_RADIUS;
        }
        else
        {
            const std::int32_t edgeCell = floorDiv(current + delta - constants::BODY_RADIUS, constants::SUBCELL_PER_CELL);
            limit                       = ((edgeCell + 1) * constants::SUBCELL_PER_CELL) + constants::BODY_RADIUS;
        }

        const bool isAhead = (delta > 0) ? (limit > current) : (limit < current);
        if (isAhead == true)
        {
            wanted = limit;
            if (_CanOccupy(candidate, world) == true)
            {
                position = candidate;
                return true;
            }
        }

        return false;
    }
}
