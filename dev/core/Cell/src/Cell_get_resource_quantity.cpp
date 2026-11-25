#include "Cell.hpp"

namespace frontier::core::cell
{
    resource::quantity_t Cell::getResourceQuantity(const resource::Resource resource) const noexcept
    {
        return (resource::isValidResource(resource) == true) ? _Resources[resource::toIndex(resource)] : 0U;
    }
}
