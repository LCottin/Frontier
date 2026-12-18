#include <gtest/gtest.h>

#include <cstdint>

#include "Simulation.hpp"
#include "Simulation_move_intent_tests.hpp"

namespace frontier::unit_test::simulation
{
    using frontier::core::simulation::Simulation;
    using frontier::core::survivor::survivorID_t;

    class SimulationMoveIntentTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationMoveIntentScenario>
    {
    };

    TEST_P(SimulationMoveIntentTest, )
    {
        const auto& scenario = GetParam();

        switch (scenario.action)
        {
            case test_data::SimulationMoveIntentAction::REJECT_UNKNOWN_SURVIVOR:
            {
                Simulation simulation;

                EXPECT_FALSE(simulation.setMoveIntent(UINT32_MAX, scenario.direction));
                break;
            }

            case test_data::SimulationMoveIntentAction::ACCEPT_KNOWN_SURVIVOR:
            {
                Simulation simulation;
                const survivorID_t id = simulation.getSurvivors().front().getID();

                EXPECT_TRUE(simulation.setMoveIntent(id, scenario.direction));
                break;
            }

            case test_data::SimulationMoveIntentAction::SETTING_DOES_NOT_MOVE:
            {
                Simulation simulation;
                const auto before = simulation.getSnapshot().survivors_snapshot.front();

                ASSERT_TRUE(simulation.setMoveIntent(before.id, scenario.direction));

                const auto after = simulation.getSnapshot().survivors_snapshot.front();

                EXPECT_EQ(before.position.x, after.position.x);
                EXPECT_EQ(before.position.y, after.position.y);
                break;
            }

            case test_data::SimulationMoveIntentAction::UPDATE_ADVANCES_TICK:
            {
                Simulation simulation;
                const survivorID_t id = simulation.getSurvivors().front().getID();

                ASSERT_TRUE(simulation.setMoveIntent(id, scenario.direction));

                const auto tick_before = simulation.getSnapshot().tick;
                simulation.update();

                EXPECT_EQ(simulation.getSnapshot().tick, tick_before + 1U);
                break;
            }

            case test_data::SimulationMoveIntentAction::CLEAR_UNKNOWN_INTENT:
            {
                Simulation simulation;

                EXPECT_NO_THROW(simulation.clearMoveIntent(UINT32_MAX));
                break;
            }

            case test_data::SimulationMoveIntentAction::IDS_RESTART_AT_ZERO:
            {
                const Simulation first;
                const Simulation second;

                EXPECT_EQ(first.getSurvivors().front().getID(),  survivorID_t{0U});
                EXPECT_EQ(second.getSurvivors().front().getID(), survivorID_t{0U});
                break;
            }
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationMoveIntentTest,
        ::testing::ValuesIn(test_data::simulation_move_intent_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationMoveIntentScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
