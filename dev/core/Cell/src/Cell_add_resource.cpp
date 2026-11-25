#include "Cell.hpp"

#include <algorithm>

namespace frontier::core::cell
{
    resource::quantity_t Cell::addResource(
        const resource::Resource   resource,
        const resource::quantity_t quantity) noexcept
    {
        resource::quantity_t added = 0U;

        if (resource::isValidResource(resource) == true)
        {
            resource::quantity_t &stock          = _Resources[resource::toIndex(resource)];
            const resource::quantity_t freeSpace = constants::MAX_QUANTITY_PER_RESOURCE - stock;

            added  = std::min(quantity, freeSpace);
            stock += added;
        }

        return added;
    }
}
