#include "Inventory.hpp"

#include <algorithm>
#include <cstdint>
#include <limits>

namespace frontier::core::inventory
{
    resource::quantity_t Inventory::getFreeSpaceFor(const resource::Resource resource) const noexcept
    {
        std::uint64_t space = 0U;

        if (resource::isValidResource(resource) == true)
        {
            const resource::quantity_t maxStack = resource::getResourceInfo(resource).maxStack;

            for (const slot_t &slot : _Slots)
            {
                if (slot.has_value() == false)
                {
                    space += maxStack;
                }
                else if (slot->resource == resource)
                {
                    space += (maxStack - slot->quantity);
                }
            }
        }

        return static_cast<resource::quantity_t>(
                    std::min<std::uint64_t>(space, std::numeric_limits<resource::quantity_t>::max()));
    }
}
