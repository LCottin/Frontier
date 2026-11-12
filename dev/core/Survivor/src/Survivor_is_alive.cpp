#include "Survivor.hpp"

bool Survivor::isAlive(void) const noexcept
{
    return _Health > 0U;
}
