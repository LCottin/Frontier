#include "Inventory.hpp"

#include <algorithm>
#include <cstdint>
#include <limits>

namespace frontier::core::inventory
{
    resource::quantity_t Inventory::count(const resource::Resource resource) const noexcept
    {
        std::uint64_t total = 0U;

        if (resource::isValidResource(resource) == true)
        {
            for (const slot_t &slot : _Slots)
            {
                if ((slot.has_value() == true) && (slot->resource == resource))
                {
                    total += slot->quantity;
                }
            }
        }

        return static_cast<resource::quantity_t>(
                    std::min<std::uint64_t>(total, std::numeric_limits<resource::quantity_t>::max()));
    }
}
