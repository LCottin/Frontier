#include "Inventory.hpp"

#include <algorithm>

namespace frontier::core::inventory
{
    resource::quantity_t Inventory::remove(
        const resource::Resource   resource,
        const resource::quantity_t quantity) noexcept
    {
        resource::quantity_t removed = 0U;

        if (resource::isValidResource(resource) == true)
        {
            resource::quantity_t remaining = quantity;

            /* Empty the last stacks first so the first ones stay full */
            for (std::size_t idx = _Slots.size(); idx > 0U; idx--)
            {
                slot_t &slot = _Slots[idx - 1U];

                if ((remaining > 0U) && slot.has_value() && (slot->resource == resource))
                {
                    const resource::quantity_t amount = std::min(remaining, slot->quantity);

                    slot->quantity -= amount;
                    remaining      -= amount;

                    if (slot->quantity == 0U)
                    {
                        slot.reset();
                    }
                }
            }

            removed = quantity - remaining;
        }

        return removed;
    }
}
