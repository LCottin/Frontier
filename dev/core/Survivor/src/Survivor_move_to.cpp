#include "Survivor.hpp"

namespace frontier::core::survivor
{
    void Survivor::moveTo(const position_t &position) noexcept
    {
        _Position        = position;
        _PrecisePosition = _ToPrecise(position);
    }
}
