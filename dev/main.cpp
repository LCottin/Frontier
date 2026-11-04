#include <iostream>

#include "Simulation.hpp"
#include "TerminalRenderer.hpp"

using namespace std;

int main(void)
{
    cout << "Hello, World!" << endl;

    Simulation        simulation(50, 50, 0);
    TerminalRenderer  terminalRenderer;

    while (true)
    {
        simulation.update();
        terminalRenderer.render(simulation.getWorld(), cout);
    }

    return 0;
}
