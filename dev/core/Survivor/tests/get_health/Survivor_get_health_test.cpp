#include <gtest/gtest.h>

#include "Survivor.hpp"
#include "Survivor_get_health_tests.hpp"

namespace frontier::unit_test::survivor
{
    using frontier::core::survivor::Survivor;

    class SurvivorGetHealthTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SurvivorGetHealthScenario>
    {
    };

    TEST_P(SurvivorGetHealthTest, )
    {
        const auto& scenario = GetParam();

        Survivor survivor(0);

        EXPECT_EQ(
            survivor.getHealth(),
            scenario.expected.expected_health);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SurvivorGetHealthTest,
        ::testing::ValuesIn(test_data::survivor_get_health_scenarios),
        [](const ::testing::TestParamInfo<test_data::SurvivorGetHealthScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
