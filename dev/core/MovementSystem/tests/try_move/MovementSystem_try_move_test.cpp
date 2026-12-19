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

    class MovementSystemAdvanceTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::MovementSystemAdvanceScenario>
    {
    };

    TEST_P(MovementSystemAdvanceTest, )
    {
        const auto& scenario = GetParam();

        World world{WorldConfig{.width = 5U, .height = 5U, .seed = 1234U}};
        for (std::size_t y = 0U; y < world.getHeight(); ++y)
        {
            for (std::size_t x = 0U; x < world.getWidth(); ++x)
            {
                world.getCell(x, y) = Cell(Terrain::GRASS);
            }
        }

        if (scenario.inputs.water_cell_is_set)
        {
            world.getCell(scenario.inputs.water_cell) = Cell(Terrain::WATER);
        }

        Survivor survivor(1U);
        survivor.moveToPrecise(scenario.inputs.position);

        const MovementSystem movement_system;

        const bool result = movement_system.advance(
            survivor,
            scenario.inputs.direction,
            world);

        EXPECT_EQ(result, scenario.expected.moved);

        EXPECT_EQ(
            survivor.getPrecisePosition().x,
            scenario.expected.position.x);

        EXPECT_EQ(
            survivor.getPrecisePosition().y,
            scenario.expected.position.y);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        MovementSystemAdvanceTest,
        ::testing::ValuesIn(test_data::movement_system_advance_scenarios),
        [](const ::testing::TestParamInfo<
            test_data::MovementSystemAdvanceScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
