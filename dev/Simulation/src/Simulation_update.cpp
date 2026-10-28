#include "Simulation.hpp"

#include <iostream>

using namespace std;

void Simulation::update(void)
{
    // Update simulation state here
    cout << "Updating simulation..." << endl;

    _time.update();

    cout << "Current tick: " << _time.getTick() << endl;
}
