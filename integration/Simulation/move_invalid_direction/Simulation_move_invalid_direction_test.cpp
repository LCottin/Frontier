#include <gtest/gtest.h>

#include "Simulation.hpp"
#include "Simulation_move_invalid_direction_tests.hpp"

namespace frontier::integration::simulation::test_data
{
    using frontier::core::simulation::Simulation;
    using frontier::core::time::tick_t;
    using frontier::core::survivor::survivorID_t;
    using frontier::core::movement_system::Direction;

    class SimulationMoveInvalidDirectionTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationMoveInvalidDirectionScenario>
    {
    };

    TEST_P(SimulationMoveInvalidDirectionTest, )
    {
        Simulation simulation;
        const auto before = simulation.getSnapshot().survivors_snapshot.front().precise_position;

        EXPECT_FALSE(
            simulation.tryMoveSurvivor(
                simulation.getSurvivors().front().getID(),
                static_cast<Direction>(UINT8_MAX)));

        const auto after = simulation.getSnapshot().survivors_snapshot.front().precise_position;
        EXPECT_EQ(after.x, before.x);
        EXPECT_EQ(after.y, before.y);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationMoveInvalidDirectionTest,
        ::testing::ValuesIn(test_data::simulation_move_invalid_direction_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationMoveInvalidDirectionScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
