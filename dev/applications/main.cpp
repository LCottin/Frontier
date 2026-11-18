#include <iostream>
#include <chrono>
#include <iostream>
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

int main(void)
{
    /* Clear screen first */
    cout << "\033[2J\033[H" << endl;

    Simulation simulation(
        frontier::applications::constants::WORLD_WIDTH,
        frontier::applications::constants::WORLD_HEIGHT,
        frontier::applications::constants::WORLD_SEED,
        frontier::applications::constants::SURVIVOR_COUNT);

    TerminalRenderer  terminalRenderer;

    while (true)
    {
        const auto nextRender = chrono::steady_clock::now();

        terminalRenderer.render(simulation, cout);

        char input;
        cout << "\nCommand (z/q/s/d, n, r, x): ";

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
                const size_t survivorCount        = simulation.getSurvivors().size();
                survivor::survivorID_t selectedID = 0;

                if (survivorCount > 1)
                {
                    cout << "Survivor ID (0-" << survivorCount - 1 << "): ";

                    if (!(cin >> selectedID))
                        break;
                }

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
                    cout << "Move failed." << endl;

                break;
            }

            case 'n':
                simulation.update();
                break;

            case 'r':
                terminalRenderer.render(simulation, cout);
                break;

            default:
                cout << "Unknown command.\n";
                break;
        }

        this_thread::sleep_until(
            nextRender + frontier::applications::constants::RENDER_INTERVAL);
    }

    return 0;
}
