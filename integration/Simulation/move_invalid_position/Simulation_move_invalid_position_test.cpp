#include <gtest/gtest.h>

#include "Simulation.hpp"
#include "Simulation_move_invalid_position_tests.hpp"

namespace frontier::integration::simulation::test_data
{
    using frontier::core::simulation::Simulation;
    using frontier::core::time::tick_t;
    using frontier::core::survivor::Survivor;
    using frontier::core::survivor::survivorID_t;
    using frontier::core::movement_system::Direction;
    using frontier::core::world::World;

    class SimulationMoveInvalidPositionTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SimulationMoveInvalidPositionScenario>
    {
    };

    TEST_P(SimulationMoveInvalidPositionTest, )
    {
        Simulation simulation;
        Survivor survivor     = simulation.getSurvivors().front();
        const survivorID_t id = survivor.getID();
        const World& world    = simulation.getWorld();

        /* Top left corner */
        survivor.moveTo({0, 0});
        EXPECT_FALSE(
            simulation.tryMoveSurvivor(
                id,
                Direction::NORTH));

        EXPECT_FALSE(
            simulation.tryMoveSurvivor(
                id,
                Direction::WEST));

        EXPECT_EQ(
            survivor.getPosition().x,
            0U);

        EXPECT_EQ(
            survivor.getPosition().y,
            0U);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SimulationMoveInvalidPositionTest,
        ::testing::ValuesIn(test_data::simulation_move_invalid_position_scenarios),
        [](const ::testing::TestParamInfo<test_data::SimulationMoveInvalidPositionScenario>& info)
        {
            return std::string(info.param.name);
        }
    );
}
