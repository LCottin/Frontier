#include "Survivor.hpp"

namespace frontier::core::survivor
{
    snapshot_t Survivor::getSnapshot(void) const noexcept
    {
        snapshot_t snapshot =
        {
            .health           = _Health,
            .satiety          = _Satiety,
            .id               = _ID,
            .position         = _Position,
            .precise_position = _PrecisePosition,
        };

        return snapshot;
    }
}
