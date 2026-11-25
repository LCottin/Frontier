#include "Cell.hpp"

namespace frontier::core::cell
{
    terrain::Terrain Cell::getTerrain(void) const noexcept
    {
        return _Terrain;
    }
}
