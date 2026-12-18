#include "World.hpp"

#include <stdexcept>
#include <string>

namespace frontier::core::world
{
    using namespace std;

    World::World(const WorldConfig &config)
        : _WorldConfig(config)
    {
        if ((_WorldConfig.width < constants::MIN_WIDTH) || (_WorldConfig.width > constants::MAX_WIDTH))
        {
            throw invalid_argument(
                "Width must be between " + to_string(constants::MIN_WIDTH)
                + " and " + to_string(constants::MAX_WIDTH) + ".");
        }

        if ((_WorldConfig.height < constants::MIN_HEIGHT) || (_WorldConfig.height > constants::MAX_HEIGHT))
        {
            throw invalid_argument(
                "Height must be between " + to_string(constants::MIN_HEIGHT)
                + " and " + to_string(constants::MAX_HEIGHT) + ".");
        }

        _Cells.resize(_WorldConfig.width * _WorldConfig.height);

        _Generate();
    }
}
