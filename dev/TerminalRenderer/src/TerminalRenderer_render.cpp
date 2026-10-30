#include "TerminalRenderer.hpp"
#include "Terrain.hpp"

using namespace std;


void TerminalRenderer::render(
    const World &world,
    ostream     &output) const
{
    output << "\n\nWorld: "
           << world.getWidth() << "x" << world.getHeight()
           << " | Seed: " << world.getSeed()
           << "\n\n\t";

    /* Print column coordinates */
    for (size_t x = 0; x < world.getWidth(); x++)
    {
        output << (x % 10);
    }

    output << "\n\n";

    /* Print terrain map */
    for (size_t y = 0; y < world.getHeight(); y++)
    {
        if (y < 10)
        {
            output << ' ';
        }

        output << y << "\t";

        for (size_t x = 0; x < world.getWidth(); x++)
        {
            const auto terrain = world.getCell(x, y);
            output << getTerrainInfo(terrain).symbol;
        }

        output << '\n';
    }

    /* Print terrain legend */
    output << "\nLegend:\n";

    for (const auto& info : terrain_info)
    {
        output << "  "
               << info.symbol << " : "
               << info.name << '\n';
    }
}
