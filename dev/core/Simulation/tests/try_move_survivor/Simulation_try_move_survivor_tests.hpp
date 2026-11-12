#ifndef __SIMULATION_TRY_MOVE_SURVIVOR_TESTS_HPP__
#define __SIMULATION_TRY_MOVE_SURVIVOR_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Simulation.hpp"

namespace frontier::unit_test::simulation::test_data
{
    using frontier::core::movement_system::Direction;

    struct SimulationTryMoveSurvivorInputs
    {
        Direction direction;
    };

    struct SimulationTryMoveSurvivorScenario
    {
        std::string_view                    name;
        SimulationTryMoveSurvivorInputs     inputs;
    };

    constexpr std::array simulation_try_move_survivor_scenarios
    {
        SimulationTryMoveSurvivorScenario
        {
            .name   = "Move_north",
            .inputs =
            {
                Direction::NORTH
            },
        },

        SimulationTryMoveSurvivorScenario
        {
            .name   = "Move_east",
            .inputs =
            {
                Direction::EAST
            },
        },

        SimulationTryMoveSurvivorScenario
        {
            .name   = "Move_south",
            .inputs =
            {
                Direction::SOUTH
            },
        },

        SimulationTryMoveSurvivorScenario
        {
            .name   = "Move_west",
            .inputs =
            {
                Direction::WEST
            },
        },
    };
}

#endif /* __SIMULATION_TRY_MOVE_SURVIVOR_TESTS_HPP__ */
