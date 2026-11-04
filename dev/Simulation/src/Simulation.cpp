#include "Simulation.hpp"

using namespace std;

Simulation::Simulation(
    const size_t width,
    const size_t height,
    const seed_t seed,
    const size_t survivors)
    : _World(width, height, seed)
{
    _Survivors.reserve(survivors);

    for (size_t i = 0; i < survivors; i++)
    {
        _Survivors.emplace_back();
        _NeedsSystem.onSurvivorCreated(_Survivors.back().getID());
    }
}
