#include <iostream>

#include "Simulation.hpp"
#include "TerminalRenderer.hpp"

using namespace std;

int main(void)
{
    /* Clear screen first */
    cout << "\033[2J\033[H" << endl;

    Simulation        simulation(20, 20, 0, 2);
    TerminalRenderer  terminalRenderer;

    while (true)
    {
        simulation.update();
        terminalRenderer.render(simulation, cout);
    }

    return 0;
}
