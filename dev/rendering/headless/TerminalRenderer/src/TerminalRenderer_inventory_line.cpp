#include "TerminalRenderer.hpp"

#include <sstream>

#include "Resource.hpp"

namespace frontier::rendering::terminal_renderer
{
    using namespace std;
    using namespace frontier::core::resource;
    using frontier::core::survivor::Survivor;

    string TerminalRenderer::_InventoryLine(const Survivor &survivor) const
    {
        const auto &slots = survivor.getInventory().getSlots();

        ostringstream line;
        size_t        usedSlots = 0U;

        line << "Inventory:";

        for (const auto &slot : slots)
        {
            if (slot.has_value() == true)
            {
                line << " [" << getResourceInfo(slot->resource).symbol << " x" << slot->quantity << "]";
                usedSlots++;
            }
        }

        if (usedSlots == 0U)
        {
            line << " empty";
        }

        line << " (" << usedSlots << "/" << slots.size() << " slots)";

        return line.str();
    }
}
