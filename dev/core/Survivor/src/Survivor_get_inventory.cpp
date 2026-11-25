#include "Survivor.hpp"

namespace frontier::core::survivor
{
    inventory::Inventory &Survivor::getInventory(void) noexcept
    {
        return _Inventory;
    }


    const inventory::Inventory &Survivor::getInventory(void) const noexcept
    {
        return _Inventory;
    }
}
