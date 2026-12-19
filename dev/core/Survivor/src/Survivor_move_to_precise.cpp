#include "Survivor.hpp"

namespace frontier::core::survivor
{
    void Survivor::moveToPrecise(const precise_position_t &position) noexcept
    {
        _PrecisePosition = position;
        _Position        =
        {
            static_cast<std::uint32_t>(position.x / constants::SUBCELL_PER_CELL),
            static_cast<std::uint32_t>(position.y / constants::SUBCELL_PER_CELL),
        };
    }
}
