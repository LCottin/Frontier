#include "Inventory.hpp"

namespace frontier::core::inventory
{
    bool Inventory::contains(
        const resource::Resource   resource,
        const resource::quantity_t quantity) const noexcept
    {
        return count(resource) >= quantity;
    }
}
