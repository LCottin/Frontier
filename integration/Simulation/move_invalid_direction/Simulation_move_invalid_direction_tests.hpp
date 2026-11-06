#ifndef __SIMULATION_MOVE_INVALID_DIRECTION_HPP__
#define __SIMULATION_MOVE_INVALID_DIRECTION_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace Frontier::integration::simulation::test_data
{
    struct SimulationMoveInvalidDirectionScenario
    {
        std::string_view name;
    };

    constexpr std::array simulation_move_invalid_direction_scenarios
    {
        SimulationMoveInvalidDirectionScenario
        {
            .name = "Move_to_invalid_direction",
        },
    };
}

#endif /* __SIMULATION_MOVE_INVALID_DIRECTION_HPP__ */
