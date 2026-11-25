#include "TerminalRenderer.hpp"
#include "Terrain.hpp"
#include "World.hpp"
#include "Survivor.hpp"

namespace frontier::rendering::terminal_renderer
{
    using namespace std;
    using namespace frontier::core::world;
    using namespace frontier::core::survivor;

    vector<string> TerminalRenderer::_Map(
        const simulation::Simulation& simulation) const
    {
        const World& world    = simulation.getWorld();
        const auto& survivors = simulation.getSurvivors();

        vector<string> map(
            world.getHeight(),
            string(world.getWidth(), ' '));

        /* Initialize terrain */
        for (size_t y = 0; y < world.getHeight(); y++)
        {
            for (size_t x = 0; x < world.getWidth(); x++)
            {
                map[y][x] = getTerrainInfo(world.getCell(x, y).getTerrain()).symbol;
            }
        }

        /* Place survivors */
        for (const Survivor& survivor : survivors)
        {
            const position_t& position = survivor.getPosition();

            if ((position.x < world.getWidth()) && (position.y < world.getHeight()))
            {
                map[position.y][position.x] = 'S';
            }
        }

        return map;
    }
}
