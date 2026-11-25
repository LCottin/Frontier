#include "TerminalRenderer.hpp"
#include "Terrain.hpp"
#include "World.hpp"
#include "Survivor.hpp"

namespace frontier::rendering::terminal_renderer
{
    using namespace std;
    using namespace frontier::core::world;
    using namespace frontier::core::survivor;
    using namespace frontier::core::terrain;

    void TerminalRenderer::render(
        const simulation::Simulation& simulation,
        ostream&                      output) const
    {
        const World& world    = simulation.getWorld();
        const auto& survivors = simulation.getSurvivors();

        const auto map = _Map(simulation);

        /* Reset cursor cursor to top-left */
        output << "\033[H";

        /* Display world settings */
        output << "\n\nWorld: "
            << world.getWidth() << "x" << world.getHeight()
            << " | Seed: " << world.getSeed()
            << "\n\n\t";

        /* Print column coordinates */
        for (size_t x = 0; x < world.getWidth(); x++)
        {
            output << (x % constants::COORDINATE_DIGIT_BASE);
        }
        output << "\n\n";

        /* Print map with row coordinates */
        for (size_t y = 0; y < world.getHeight(); y++)
        {
            output << ((y < constants::COORDINATE_DIGIT_BASE) ? " " : "")
                << y << "\t"
                << map[y] << '\n';
        }

        /* Print terrain legend */
        output << "\nLegend:\n";
        for (const auto& info : terrain_info)
        {
            output << "  "
                << info.symbol << " : "
                << info.name << '\n';
        }

        /* Print resource legend */
        output << "\nResources:\n";
        for (const auto& info : frontier::core::resource::resource_info)
        {
            output << "  "
                << info.symbol << " : "
                << info.name << " (max stack: " << info.maxStack << ")\n";
        }

        /* Print survivors information */
        if (survivors.empty() == false)
        {
            output << "\nSurvivors:\n";
            for (const Survivor& survivor : survivors)
            {
                output << "\033[2K  ";
                survivor.displayInfo(output);
                output << '\n';

                output << "\033[2K    " << _InventoryLine(survivor) << '\n';
                output << "\033[2K    " << _AvailableResourcesLine(survivor, world) << "\n\n";
            }
        }

        /* Clear remaining lines from previous frame */
        output << "\033[J";

        output.flush();
    }
}
