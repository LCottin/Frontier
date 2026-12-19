#ifndef __MOVEMENT_SYSTEM_HPP__
#define __MOVEMENT_SYSTEM_HPP__

#include "Survivor.hpp"
#include "World.hpp"

namespace frontier::core::movement_system
{
    namespace survivor = frontier::core::survivor;
    namespace world    = frontier::core::world;

    namespace constants
    {
        inline constexpr std::int32_t SUBCELL_PER_CELL = survivor::constants::SUBCELL_PER_CELL;
        inline constexpr std::int32_t STRAIGHT_STEP    = 1000;
        inline constexpr std::int32_t DIAGONAL_STEP    = (STRAIGHT_STEP * 70711) / 100000;
        inline constexpr std::int32_t BODY_RADIUS      = 250;
    }

    enum class Direction: std::uint8_t
    {
        NORTH,
        SOUTH,
        EAST,
        WEST,
        NORTH_EAST,
        NORTH_WEST,
        SOUTH_EAST,
        SOUTH_WEST
    };

    class MovementSystem
    {
        public:
            /*
             * One simulation tick of continuous movement. Same distance whatever the
             * direction; slides along obstacles instead of stopping dead.
             * Returns true if the survivor moved at all.
             */
            bool advance(
                survivor::Survivor     &survivor,
                Direction               direction,
                const world::World     &world)         const;

        private:
            bool _CanOccupy(
                const survivor::precise_position_t &position,
                const world::World                 &world)     const noexcept;

            bool _MoveAlongAxis(
                survivor::precise_position_t &position,
                bool                          horizontal,
                std::int32_t                  delta,
                const world::World           &world)           const noexcept;
    };
}

#endif /* __MOVEMENT_SYSTEM_HPP__ */
