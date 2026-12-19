#ifndef __SIMULATION_MOVE_INVALID_POSITION_HPP__
#define __SIMULATION_MOVE_INVALID_POSITION_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace frontier::integration::simulation::test_data
{
    struct SimulationMoveBoundaryScenario
    {
        std::string_view name;
    };

    constexpr std::array simulation_move_boundary_scenarios
    {
        SimulationMoveBoundaryScenario
        {
            .name = "Movement_stops_at_world_boundary",
        },
    };
}

#endif /* __SIMULATION_MOVE_INVALID_POSITION_HPP__ */
