#include "Cell.hpp"

namespace frontier::core::cell
{
    Cell::Cell(const terrain::Terrain terrain) noexcept
    {
        _Terrain = terrain;
        _Resources.fill(0U);
    }
}
