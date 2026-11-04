#include "Simulation.hpp"

#include <iostream>

using namespace std;

void Simulation::update(void)
{
    // Update simulation state here
    cout << "Updating simulation..." << endl;

    _Time.update();
    _NeedsSystem.update(_Survivors);

    cout << "Current tick: " << _Time.getTick() << endl;
}
