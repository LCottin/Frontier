#include "Survivor.hpp"

void Survivor::reduceSatiety(const std::uint8_t amount) noexcept
{
    if (amount >= _Satiety)
    {
        _Satiety = 0U;
    }
    else
    {
        _Satiety -= amount;
    }
}
