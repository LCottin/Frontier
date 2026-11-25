#include "Cell.hpp"

#include <algorithm>

namespace frontier::core::cell
{
    resource::quantity_t Cell::takeResource(
        const resource::Resource   resource,
        const resource::quantity_t quantity) noexcept
    {
        resource::quantity_t taken = 0U;

        if (resource::isValidResource(resource) == true)
        {
            resource::quantity_t &stock = _Resources[resource::toIndex(resource)];

            taken  = std::min(quantity, stock);
            stock -= taken;
        }

        return taken;
    }
}
