#include "Survivor.hpp"

namespace frontier::core::survivor
{
    bool Survivor::isAlive(void) const noexcept
    {
        return _Health > 0U;
    }
}
