#include "Survivor.hpp"

namespace frontier::core::survivor
{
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
}
