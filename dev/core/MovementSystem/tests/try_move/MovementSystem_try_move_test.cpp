#include <gtest/gtest.h>

#include "MovementSystem.hpp"
#include "MovementSystem_try_move_test.hpp"

namespace frontier::unit_test::movement_system
{
    using frontier::core::movement_system::MovementSystem;
    using frontier::core::world::World;
    using frontier::core::world::WorldConfig;
    using frontier::core::survivor::Survivor;
    using frontier::core::cell::Cell;
    using frontier::core::terrain::Terrain;

    class MovementSystemTryMoveTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::MovementSystemTryMoveScenario>
    {
    };

    TEST_P(MovementSystemTryMoveTest, )
    {
        const auto& scenario = GetParam();

        World world{WorldConfig{.width = 5U, .height = 5U, .seed = 1234U}};

        if (scenario.inputs.destination_is_water)
        {
            world.getCell(0U, 1U) = Cell(Terrain::WATER);
        }
        else if (
            (scenario.inputs.direction == test_data::Direction::NORTH_EAST)
            || (scenario.inputs.direction == test_data::Direction::NORTH_WEST)
            || (scenario.inputs.direction == test_data::Direction::SOUTH_EAST)
            || (scenario.inputs.direction == test_data::Direction::SOUTH_WEST))
        {
            world.getCell(scenario.expected.position) = Cell(Terrain::GRASS);
        }

        Survivor survivor(1, scenario.inputs.position);
        survivor.moveTo(scenario.inputs.position);

        const MovementSystem movement_system;

        const bool result = movement_system.tryMove(
                                                survivor,
                                                scenario.inputs.direction,
                                                world);

        EXPECT_EQ(result, scenario.expected.success);

        EXPECT_EQ(
            survivor.getPosition().x,
            scenario.expected.position.x);

        EXPECT_EQ(
            survivor.getPosition().y,
            scenario.expected.position.y);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        MovementSystemTryMoveTest,
        ::testing::ValuesIn(test_data::movement_system_try_move_scenarios),
        [](const ::testing::TestParamInfo<
            test_data::MovementSystemTryMoveScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
