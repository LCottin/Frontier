#include "Inventory.hpp"

#include <algorithm>

namespace frontier::core::inventory
{
    resource::quantity_t Inventory::add(
        const resource::Resource   resource,
        const resource::quantity_t quantity) noexcept
    {
        resource::quantity_t added = 0U;

        if (resource::isValidResource(resource) == true)
        {
            resource::quantity_t       remaining = quantity;
            const resource::quantity_t maxStack = resource::getResourceInfo(resource).maxStack;

            /* First top up the stacks already holding this resource... */
            for (slot_t &slot : _Slots)
            {
                if ((remaining > 0U) && (slot.has_value() == true) && (slot->resource == resource) && (slot->quantity < maxStack))
                {
                    const resource::quantity_t amount = std::min(remaining, maxStack - slot->quantity);

                    slot->quantity += amount;
                    remaining      -= amount;
                }
            }

            /* ...then open new stacks in the empty slots */
            for (slot_t &slot : _Slots)
            {
                if ((remaining > 0U) && (slot.has_value() == false))
                {
                    const resource::quantity_t amount = std::min(remaining, maxStack);

                    slot       = resource::ResourceStack{resource, amount};
                    remaining -= amount;
                }
            }

            added = quantity - remaining;
        }

        return added;
    }
}
