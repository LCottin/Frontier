#include "Survivor.hpp"

Survivor::Survivor(const survivorID_t id) noexcept
{
    _ID         = id;
    _Position   = {0, 0};
    _Satiety    = 100;
    _Health     = 100;
}
