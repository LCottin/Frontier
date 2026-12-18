#include <iostream>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

#include "Simulation.hpp"
#include "TerminalRenderer.hpp"
#include "MovementSystem.hpp"

using namespace std;
using namespace chrono_literals;
using namespace frontier::core::simulation;
using namespace frontier::core::movement_system;
using namespace frontier::rendering::terminal_renderer;

namespace frontier::applications::constants
{
    inline constexpr std::size_t                   WORLD_WIDTH       =  10U;
    inline constexpr std::size_t                   WORLD_HEIGHT      =  10U;
    inline constexpr frontier::core::world::seed_t WORLD_SEED        = 141U;
    inline constexpr std::size_t                   SURVIVOR_COUNT    =   2U;
    inline constexpr auto                          RENDER_INTERVAL   = 250ms;
}

namespace
{
    /* Ask which survivor to use (no question when there is only one) */
    bool askSurvivorID(
        const Simulation        &simulation,
        survivor::survivorID_t  &id)
    {
        const size_t survivorCount = simulation.getSurvivors().size();
        bool         valid         = true;

        id = 0;

        if (survivorCount > 1)
        {
            cout << "Survivor ID (0-" << survivorCount - 1 << "): ";
            valid = static_cast<bool>(cin >> id);
        }

        return valid;
    }

    /* Ask which resource to use; returns false if the input stream failed */
    bool askResource(
        resource::Resource &selected,
        bool               &known)
    {
        constexpr size_t resourceCount = resource::constants::RESOURCE_COUNT;

        size_t index = 0;

        cout << "Resource (";
        for (size_t i = 0; i < resourceCount; i++)
        {
            cout << i << "=" << resource::getResourceInfo(static_cast<resource::Resource>(i)).name
                 << ((i + 1 < resourceCount) ? ", " : "");
        }
        cout << "): ";

        const bool valid = static_cast<bool>(cin >> index);

        known = valid && (index < resourceCount);

        if (known)
        {
            selected = static_cast<resource::Resource>(index);
        }

        return valid;
    }

    bool askQuantity(resource::quantity_t &quantity)
    {
        cout << "Quantity: ";
        return static_cast<bool>(cin >> quantity);
    }
}

int main(void)
{
    /* Clear screen first */
    cout << "\033[2J\033[H" << endl;

    Simulation simulation(
        {
            frontier::applications::constants::WORLD_WIDTH,
            frontier::applications::constants::WORLD_HEIGHT,
            frontier::applications::constants::WORLD_SEED
        },
        frontier::applications::constants::SURVIVOR_COUNT);

    TerminalRenderer  terminalRenderer;

    /* Result of the last command, displayed under the next frame */
    string status;

    while (true)
    {
        const auto nextRender = chrono::steady_clock::now();

        terminalRenderer.render(simulation, cout);

        if (status.empty() == false)
        {
            cout << "\n" << status << endl;
            status.clear();
        }

        char input;
        cout << "\nCommand (z/q/s/d move, g gather, p drop, n tick, r refresh, x exit): ";

        if (!(cin >> input))
            break;

        if (input == 'x')
            break;

        switch (input)
        {
            case 'z':
            case 's':
            case 'q':
            case 'd':
            {
                survivor::survivorID_t selectedID = 0;

                if (!askSurvivorID(simulation, selectedID))
                    break;

                Direction direction;

                switch (input)
                {
                    case 'z': direction = Direction::NORTH; break;
                    case 's': direction = Direction::SOUTH; break;
                    case 'q': direction = Direction::WEST;  break;
                    case 'd': direction = Direction::EAST;  break;
                }

                bool trying = simulation.tryMoveSurvivor(selectedID, direction);
                if (!trying)
                    status = "Move failed.";

                break;
            }

            case 'g':
            case 'p':
            {
                survivor::survivorID_t selectedID = 0;
                resource::Resource     selected   = resource::Resource::WOOD;
                resource::quantity_t   quantity   = 0;
                bool                   known      = false;

                if (!askSurvivorID(simulation, selectedID))
                    break;

                if (!askResource(selected, known))
                    break;

                if (!known)
                {
                    status = "Unknown resource.";
                    break;
                }

                if (!askQuantity(quantity))
                    break;

                const resource::quantity_t moved = (input == 'g')
                    ? simulation.tryGatherResource(selectedID, selected, quantity)
                    : simulation.tryDropResource(selectedID, selected, quantity);

                status = string((input == 'g') ? "Gathered " : "Dropped ")
                    + to_string(moved) + " x "
                    + string(resource::getResourceInfo(selected).name) + ".";

                break;
            }

            case 'n':
                simulation.update();
                break;

            case 'r':
                terminalRenderer.render(simulation, cout);
                break;

            default:
                status = "Unknown command.";
                break;
        }

        this_thread::sleep_until(
            nextRender + frontier::applications::constants::RENDER_INTERVAL);
    }

    return 0;
}
