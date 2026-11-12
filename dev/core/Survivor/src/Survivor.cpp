#include "Survivor.hpp"

Survivor::Survivor(
    const survivorID_t id,
    const position_t   &position) noexcept
{
    _ID         = id;
    _Position   = position;
    _Satiety    = 100;
    _Health     = 100;
}
