#include <gtest/gtest.h>

#include "Simulation.hpp"
#include "Simulation_try_move_survivor_tests.hpp"

namespace frontier::unit_test::simulation
{
    using frontier::core::simulation::Simulation;
    using frontier::core::world::WorldConfig;

    class SimulationTryMoveSurvivorTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationTryMoveSurvivorScenario>
    {
    };

    TEST_P(SimulationTryMoveSurvivorTest, )
    {
        const auto& scenario = GetParam();

        switch (scenario.action)
        {
            case test_data::Action::REJECT_UNKNOWN_SURVIVOR:
            {
                Simulation simulation{WorldConfig{.width = 1U, .height = 1U, .seed = 1U}, 0U};

                EXPECT_FALSE(simulation.tryMoveSurvivor(UINT32_MAX, scenario.direction));
                break;
            }

            case test_data::Action::ADVANCE_TO_WORLD_BOUNDARY:
            {
                Simulation simulation{WorldConfig{.width = 5U, .height = 5U, .seed = 1U}, 1U};
                auto* survivor = simulation.findSurvivorById(0U);
                ASSERT_NE(survivor, nullptr);
                survivor->moveTo({0U, 0U});
                ASSERT_TRUE(simulation.getWorld().canMoveTo({0U, 0U}));

                EXPECT_TRUE(simulation.tryMoveSurvivor(survivor->getID(), scenario.direction));
                EXPECT_EQ(survivor->getPrecisePosition().x, 250);
                EXPECT_EQ(survivor->getPrecisePosition().y, 500);

                EXPECT_FALSE(simulation.tryMoveSurvivor(survivor->getID(), scenario.direction));
                EXPECT_EQ(survivor->getPrecisePosition().x, 250);
                EXPECT_EQ(survivor->getPrecisePosition().y, 500);
                break;
            }
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationTryMoveSurvivorTest,
        ::testing::ValuesIn(test_data::simulation_try_move_survivor_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationTryMoveSurvivorScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
