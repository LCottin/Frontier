#include "Inventory.hpp"

#include <algorithm>

namespace frontier::core::inventory
{
    bool Inventory::isEmpty(void) const noexcept
    {
        return std::none_of(
                    _Slots.begin(),
                    _Slots.end(),
                    [](const slot_t &slot)
                    {
                        return slot.has_value();
                    });
    }
}
