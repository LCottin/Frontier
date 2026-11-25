#include "Inventory.hpp"

namespace frontier::core::inventory
{
    const slots_t &Inventory::getSlots(void) const noexcept
    {
        return _Slots;
    }
}
