#ifndef __SIMULATION_MOVE_INVALID_POSITION_HPP__
#define __SIMULATION_MOVE_INVALID_POSITION_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace frontier::integration::simulation::test_data
{
    struct SimulationMoveInvalidPositionScenario
    {
        std::string_view name;
    };

    constexpr std::array simulation_move_invalid_position_scenarios
    {
        SimulationMoveInvalidPositionScenario
        {
            .name = "Move_to_invalid_position",
        },
    };
}

#endif /* __SIMULATION_MOVE_INVALID_POSITION_HPP__ */
