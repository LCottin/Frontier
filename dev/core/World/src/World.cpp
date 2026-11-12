#include "World.hpp"

#include <stdexcept>

namespace frontier::core::world
{
    using namespace std;

    World::World(
        const size_t width,
        const size_t height,
        const seed_t seed)
    {
        _Width  = width;
        _Height = height;
        _Seed   = seed;

        if ((_Width == 0) || (_Width > 1920))
        {
            throw invalid_argument("Width must be between 1 and 1920.");
        }

        if ((_Height == 0) || (_Height > 1080))
        {
            throw invalid_argument("Height must be between 1 and 1080.");
        }

        _Cells.resize(_Width * _Height);

        _Generate();
    }
}
