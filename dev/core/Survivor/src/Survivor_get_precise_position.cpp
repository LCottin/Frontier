#include "Survivor.hpp"

namespace frontier::core::survivor
{
    const precise_position_t &Survivor::getPrecisePosition(void) const noexcept
    {
        return _PrecisePosition;
    }
}
