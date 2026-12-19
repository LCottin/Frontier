#include <gtest/gtest.h>

#include <cstdint>

#include "Simulation.hpp"
#include "Simulation_move_intent_tests.hpp"

namespace frontier::unit_test::simulation
{
    using frontier::core::simulation::Simulation;
    using frontier::core::survivor::survivorID_t;
    using frontier::core::world::WorldConfig;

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
                EXPECT_EQ(before.precise_position.x, after.precise_position.x);
                EXPECT_EQ(before.precise_position.y, after.precise_position.y);
                break;
            }

            case test_data::SimulationMoveIntentAction::UPDATE_APPLIES_MOVE_INTENT:
            {
                Simulation simulation{
                    WorldConfig{.width = 5U, .height = 5U, .seed = 1U},
                    1U
                };
                const survivorID_t id = simulation.getSurvivors().front().getID();
                auto* survivor = simulation.findSurvivorById(id);
                ASSERT_NE(survivor, nullptr);
                survivor->moveTo({0U, 0U});

                ASSERT_TRUE(simulation.setMoveIntent(id, scenario.direction));

                const auto before = simulation.getSnapshot();
                simulation.update();
                const auto after = simulation.getSnapshot();

                EXPECT_EQ(after.tick, before.tick + 1U);
                ASSERT_EQ(after.survivors_snapshot.size(), 1U);
                EXPECT_EQ(after.survivors_snapshot.front().precise_position.x, 250);
                EXPECT_EQ(after.survivors_snapshot.front().precise_position.y, 500);

                simulation.update();
                const auto after_second_update = simulation.getSnapshot();
                EXPECT_EQ(after_second_update.survivors_snapshot.front().precise_position.x, 250);
                EXPECT_EQ(after_second_update.survivors_snapshot.front().precise_position.y, 500);
                break;
            }

            case test_data::SimulationMoveIntentAction::CLEAR_UNKNOWN_INTENT:
            {
                Simulation simulation;

                EXPECT_NO_THROW(simulation.clearMoveIntent(UINT32_MAX));
                break;
            }

            case test_data::SimulationMoveIntentAction::CLEAR_KNOWN_INTENT:
            {
                Simulation simulation{
                    WorldConfig{.width = 5U, .height = 5U, .seed = 1U},
                    1U
                };
                const survivorID_t id = simulation.getSurvivors().front().getID();
                auto* survivor = simulation.findSurvivorById(id);
                ASSERT_NE(survivor, nullptr);
                survivor->moveTo({0U, 0U});

                ASSERT_TRUE(simulation.setMoveIntent(id, scenario.direction));
                simulation.clearMoveIntent(id);
                simulation.update();

                const auto after = simulation.getSnapshot().survivors_snapshot.front();
                EXPECT_EQ(after.precise_position.x, 500);
                EXPECT_EQ(after.precise_position.y, 500);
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
