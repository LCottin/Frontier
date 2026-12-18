#ifndef __SURVIVOR_HPP__
#define __SURVIVOR_HPP__

#include <cstdint>
#include <ostream>

#include "Inventory.hpp"

namespace frontier::core::survivor
{
    namespace inventory = frontier::core::inventory;

    using survivorID_t = std::uint32_t;

    typedef struct
    {
        std::uint32_t x;
        std::uint32_t y;
    } position_t;

    namespace constants
    {
        inline constexpr std::uint8_t INITIAL_SATIETY  = 100U;
        inline constexpr std::uint8_t INITIAL_HEALTH   = 100U;
        inline constexpr position_t   INITIAL_POSITION = {0U, 0U};
    }

    typedef struct
    {
        std::uint8_t health;
        std::uint8_t satiety;
        survivorID_t id;
        position_t   position;
    } snapshot_t;


    class Survivor
    {
        public:
            Survivor(
                const survivorID_t id,
                const position_t &position = constants::INITIAL_POSITION)              noexcept;

            survivorID_t       getID(void)                                       const noexcept;
            const position_t  &getPosition(void)                                 const noexcept;
            std::uint8_t       getSatiety(void)                                  const noexcept;
            std::uint8_t       getHealth(void)                                   const noexcept;
            inventory::Inventory       &getInventory(void)                             noexcept;
            const inventory::Inventory &getInventory(void)                       const noexcept;
            void               takeDamage(const std::uint8_t damage)                   noexcept;
            void               reduceSatiety(const std::uint8_t amount)                noexcept;
            bool               isAlive(void)                                     const noexcept;
            void               moveTo(const position_t &position)                      noexcept;
            void               displayInfo(std::ostream& output)                 const noexcept;
            snapshot_t         getSnapshot(void)                                 const noexcept;

        private:
            survivorID_t         _ID;
            position_t           _Position;
            std::uint8_t         _Satiety;
            std::uint8_t         _Health;
            inventory::Inventory _Inventory;
    };
}

#endif /* __SURVIVOR_HPP__ */
