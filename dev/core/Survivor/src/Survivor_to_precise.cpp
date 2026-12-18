#include "Survivor.hpp"

namespace frontier::core::survivor
{
    precise_position_t Survivor::_ToPrecise(const position_t &cell) noexcept
    {
        return precise_position_t
                {
                    static_cast<std::int32_t>(cell.x) * constants::SUBCELL_PER_CELL + (constants::SUBCELL_PER_CELL / 2),
                    static_cast<std::int32_t>(cell.y) * constants::SUBCELL_PER_CELL + (constants::SUBCELL_PER_CELL / 2),
                };
    }
}
