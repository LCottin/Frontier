#ifndef __SIMULATION_MOVE_INTENT_TESTS_HPP__
#define __SIMULATION_MOVE_INTENT_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Simulation.hpp"

namespace frontier::unit_test::simulation::test_data
{
    using frontier::core::movement_system::Direction;

    enum class SimulationMoveIntentAction : std::uint8_t
    {
        REJECT_UNKNOWN_SURVIVOR,
        ACCEPT_KNOWN_SURVIVOR,
        SETTING_DOES_NOT_MOVE,
        UPDATE_ADVANCES_TICK,
        CLEAR_UNKNOWN_INTENT,
        IDS_RESTART_AT_ZERO
    };

    struct SimulationMoveIntentScenario
    {
        std::string_view             name;
        SimulationMoveIntentAction   action;
        Direction                    direction;
    };

    constexpr std::array simulation_move_intent_scenarios
    {
        SimulationMoveIntentScenario
        {
            .name      = "Unknown_survivor_is_rejected",
            .action    = SimulationMoveIntentAction::REJECT_UNKNOWN_SURVIVOR,
            .direction = Direction::NORTH
        },
        SimulationMoveIntentScenario
        {
            .name      = "Known_survivor_is_accepted",
            .action    = SimulationMoveIntentAction::ACCEPT_KNOWN_SURVIVOR,
            .direction = Direction::EAST
        },
        SimulationMoveIntentScenario
        {
            .name      = "Setting_an_intent_does_not_move_the_survivor",
            .action    = SimulationMoveIntentAction::SETTING_DOES_NOT_MOVE,
            .direction = Direction::SOUTH
        },
        SimulationMoveIntentScenario
        {
            .name      = "Update_with_an_intent_advances_the_tick",
            .action    = SimulationMoveIntentAction::UPDATE_ADVANCES_TICK,
            .direction = Direction::WEST
        },
        SimulationMoveIntentScenario
        {
            .name      = "Clearing_an_unknown_intent_is_harmless",
            .action    = SimulationMoveIntentAction::CLEAR_UNKNOWN_INTENT,
            .direction = Direction::NORTH
        },
        SimulationMoveIntentScenario
        {
            .name      = "Survivor_ids_restart_at_zero_for_each_simulation",
            .action    = SimulationMoveIntentAction::IDS_RESTART_AT_ZERO,
            .direction = Direction::NORTH
        }
    };
}

#endif /* __SIMULATION_MOVE_INTENT_TESTS_HPP__ */
