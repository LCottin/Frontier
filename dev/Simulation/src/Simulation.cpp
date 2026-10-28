#include "Simulation.hpp"

Simulation::Simulation(
    const size_t width,
    const size_t height,
    const seed_t seed)
    : _world(width, height, seed)
{
}
