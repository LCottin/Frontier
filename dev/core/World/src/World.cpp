#include "World.hpp"

#include <stdexcept>
#include <string>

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

        if ((_Width < constants::MIN_WIDTH) || (_Width > constants::MAX_WIDTH))
        {
            throw invalid_argument(
                "Width must be between " + to_string(constants::MIN_WIDTH)
                + " and " + to_string(constants::MAX_WIDTH) + ".");
        }

        if ((_Height < constants::MIN_HEIGHT) || (_Height > constants::MAX_HEIGHT))
        {
            throw invalid_argument(
                "Height must be between " + to_string(constants::MIN_HEIGHT)
                + " and " + to_string(constants::MAX_HEIGHT) + ".");
        }

        _Cells.resize(_Width * _Height);

        _Generate();
    }
}
