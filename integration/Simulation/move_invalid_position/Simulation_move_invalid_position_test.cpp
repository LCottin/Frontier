#include <gtest/gtest.h>

#include "Simulation.hpp"
#include "Simulation_move_invalid_position_tests.hpp"

namespace frontier::integration::simulation::test_data
{
    using frontier::core::simulation::Simulation;
    using frontier::core::movement_system::Direction;
    using frontier::core::world::WorldConfig;

    class SimulationMoveBoundaryTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationMoveBoundaryScenario>
    {
    };

    TEST_P(SimulationMoveBoundaryTest, )
    {
        const auto& scenario = GetParam();
        SCOPED_TRACE(std::string(scenario.name));

        Simulation simulation{
            WorldConfig{.width = 5U, .height = 5U, .seed = 1U},
            1U
        };
        auto* survivor = simulation.findSurvivorById(0U);
        ASSERT_NE(survivor, nullptr);
        survivor->moveTo({0U, 0U});
        ASSERT_TRUE(simulation.getWorld().canMoveTo({0U, 0U}));

        EXPECT_TRUE(simulation.tryMoveSurvivor(survivor->getID(), Direction::WEST));
        EXPECT_EQ(survivor->getPrecisePosition().x, 250);
        EXPECT_EQ(survivor->getPrecisePosition().y, 500);

        EXPECT_FALSE(simulation.tryMoveSurvivor(survivor->getID(), Direction::WEST));
        EXPECT_EQ(survivor->getPrecisePosition().x, 250);
        EXPECT_EQ(survivor->getPrecisePosition().y, 500);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationMoveBoundaryTest,
        ::testing::ValuesIn(test_data::simulation_move_boundary_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationMoveBoundaryScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
