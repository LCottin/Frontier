#include "Survivor.hpp"

void Survivor::takeDamage(const std::uint8_t damage) noexcept
{
    if (damage >= _Health)
    {
        _Health = 0U;
    }
    else
    {
        _Health -= damage;
    }
}
