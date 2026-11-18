#include <gtest/gtest.h>

#include "Survivor.hpp"
#include "Survivor_move_to_tests.hpp"

namespace frontier::unit_test::survivor
{
    using frontier::core::survivor::Survivor;

    class SurvivorMoveToTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SurvivorMoveToScenario>
    {
    };

    TEST_P(SurvivorMoveToTest, )
    {
        const auto& scenario = GetParam();

        Survivor survivor(1, scenario.inputs.initial_position);
        survivor.moveTo(scenario.inputs.final_position);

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
        SurvivorMoveToTest,
        ::testing::ValuesIn(test_data::survivor_move_to_scenarios),
        [](const ::testing::TestParamInfo<test_data::SurvivorMoveToScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
