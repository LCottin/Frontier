#include "World.hpp"

World::World(
    const std::size_t width,
    const std::size_t height,
    const seed_t      seed)
{
    _Width  = width;
    _Height = height;
    _Seed   = seed;

    _Cells.resize(_Width * _Height);

    _Generate();
}
