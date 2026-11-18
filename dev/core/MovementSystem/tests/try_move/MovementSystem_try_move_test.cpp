#include <gtest/gtest.h>

#include "MovementSystem.hpp"
#include "MovementSystem_try_move_test.hpp"

namespace frontier::unit_test::movement_system
{
    using frontier::core::movement_system::MovementSystem;
    using frontier::core::world::World;
    using frontier::core::survivor::Survivor;

    class MovementSystemTryMoveTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::MovementSystemTryMoveScenario>
    {
    };

    TEST_P(MovementSystemTryMoveTest, )
    {
        const auto& scenario = GetParam();

        const World world(5, 5, 12345);

        Survivor survivor(1, scenario.inputs.position);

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
