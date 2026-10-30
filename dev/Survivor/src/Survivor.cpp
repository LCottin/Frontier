#include "Survivor.hpp"

static survivorID_t G_survivor_id = 0;

Survivor::Survivor() noexcept
{
    _ID         = G_survivor_id++;
    _Position   = {0, 0};
    _Satiety    = 100;
    _Health     = 100;
}
