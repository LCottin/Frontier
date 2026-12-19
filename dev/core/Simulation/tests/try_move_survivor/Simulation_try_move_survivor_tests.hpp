#ifndef __SIMULATION_TRY_MOVE_SURVIVOR_TESTS_HPP__
#define __SIMULATION_TRY_MOVE_SURVIVOR_TESTS_HPP__

#include <array>
#include <string_view>

#include "Simulation.hpp"

namespace frontier::unit_test::simulation::test_data
{
    using frontier::core::movement_system::Direction;

    enum class Action
    {
        REJECT_UNKNOWN_SURVIVOR,
        ADVANCE_TO_WORLD_BOUNDARY
    };

    struct SimulationTryMoveSurvivorScenario
    {
        std::string_view name;
        Action          action;
        Direction       direction;
    };

    constexpr std::array simulation_try_move_survivor_scenarios
    {
        SimulationTryMoveSurvivorScenario
        {
            .name      = "Unknown_survivor_is_rejected",
            .action    = Action::REJECT_UNKNOWN_SURVIVOR,
            .direction = Direction::WEST
        },
        SimulationTryMoveSurvivorScenario
        {
            .name      = "Movement_stops_at_world_boundary",
            .action    = Action::ADVANCE_TO_WORLD_BOUNDARY,
            .direction = Direction::WEST
        }
    };
}

#endif /* __SIMULATION_TRY_MOVE_SURVIVOR_TESTS_HPP__ */
