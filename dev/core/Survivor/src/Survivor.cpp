#include "Survivor.hpp"

namespace frontier::core::survivor
{
    Survivor::Survivor(
        const survivorID_t id,
        const position_t   &position) noexcept:
            _ID(id),
            _Position(position),
            _PrecisePosition(_ToPrecise(position)),
            _Satiety(constants::INITIAL_SATIETY),
            _Health(constants::INITIAL_HEALTH)
    {
    }
}
