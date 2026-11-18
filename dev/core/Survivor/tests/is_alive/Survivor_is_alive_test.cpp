#include <gtest/gtest.h>

#include "Survivor.hpp"
#include "Survivor_is_alive_tests.hpp"

namespace frontier::unit_test::survivor
{
    using frontier::core::survivor::Survivor;

    class SurvivorIsAliveTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SurvivorIsAliveScenario>
    {
    };

    TEST_P(SurvivorIsAliveTest, )
    {
        const auto& scenario = GetParam();

        Survivor survivor(0);
        survivor.takeDamage(scenario.inputs.damage);

        EXPECT_EQ(
            survivor.isAlive(),
            scenario.expected.isAlive);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SurvivorIsAliveTest,
        ::testing::ValuesIn(test_data::survivor_is_alive_scenarios),
        [](const ::testing::TestParamInfo<test_data::SurvivorIsAliveScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
