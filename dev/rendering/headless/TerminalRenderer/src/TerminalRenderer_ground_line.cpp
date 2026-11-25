#include "TerminalRenderer.hpp"

#include <sstream>

#include "Resource.hpp"

namespace frontier::rendering::terminal_renderer
{
    using namespace std;
    using namespace frontier::core::resource;
    using frontier::core::survivor::Survivor;
    using frontier::core::world::World;

    string TerminalRenderer::_AvailableResourcesLine(
        const Survivor &survivor,
        const World    &world) const
    {
        const auto &position = survivor.getPosition();

        ostringstream line;
        line << "Available resources:";

        if ((position.x < world.getWidth()) && (position.y < world.getHeight()))
        {
            const auto &cell = world.getCell(position);

            for (size_t i = 0U; i < frontier::core::resource::constants::RESOURCE_COUNT; i++)
            {
                const Resource resource   = static_cast<Resource>(i);
                const quantity_t quantity = cell.getResourceQuantity(resource);

                line << ((i == 0U) ? " " : ", ")
                    << getResourceInfo(resource).name.front() << "=" << quantity;
            }
        }
        else
        {
            line << " outside of the world";
        }

        return line.str();
    }
}
