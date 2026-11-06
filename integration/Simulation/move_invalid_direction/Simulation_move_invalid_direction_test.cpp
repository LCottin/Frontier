#include <gtest/gtest.h>

#include "Simulation.hpp"
#include "Simulation_move_invalid_direction_tests.hpp"

namespace Frontier::integration::simulation::test_data
{
    class SimulationMoveInvalidDirectionTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationMoveInvalidDirectionScenario>
    {
    };

    TEST_P(SimulationMoveInvalidDirectionTest, )
    {
        Simulation simulation;

        EXPECT_FALSE(
            simulation.tryMoveSurvivor(
                simulation.getSurvivors().front().getID(),
                static_cast<Direction>(UINT8_MAX)));
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationMoveInvalidDirectionTest,
        ::testing::ValuesIn(test_data::simulation_move_invalid_direction_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationMoveInvalidDirectionScenario>& info)
        {
            return std::string(info.param.name);
        }
    );
}
