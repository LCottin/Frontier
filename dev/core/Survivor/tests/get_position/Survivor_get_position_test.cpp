#include <gtest/gtest.h>

#include "Survivor.hpp"
#include "Survivor_get_position_tests.hpp"

namespace frontier::unit_test::survivor
{
    using frontier::core::survivor::Survivor;

    class SurvivorGetPositionTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SurvivorGetPositionScenario>
    {
    };

    TEST_P(SurvivorGetPositionTest, )
    {
        const auto& scenario = GetParam();

        const Survivor survivor = [&]() -> Survivor
        {
            if (scenario.inputs.use_default == false)
            {
                return Survivor(
                    0,
                    scenario.inputs.position);
            }

            return Survivor(0);
        }();

        EXPECT_EQ(
            survivor.getPosition().x,
            scenario.expected.position.x);

        EXPECT_EQ(
            survivor.getPosition().y,
            scenario.expected.position.y);

        EXPECT_EQ(
            survivor.getPrecisePosition().x,
            scenario.expected.precise_position.x);

        EXPECT_EQ(
            survivor.getPrecisePosition().y,
            scenario.expected.precise_position.y);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SurvivorGetPositionTest,
        ::testing::ValuesIn(test_data::survivor_get_position_scenarios),
        [](const ::testing::TestParamInfo<test_data::SurvivorGetPositionScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
