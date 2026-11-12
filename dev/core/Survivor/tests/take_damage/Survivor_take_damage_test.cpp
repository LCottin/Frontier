#include <gtest/gtest.h>

#include "Survivor.hpp"
#include "Survivor_take_damage_tests.hpp"

namespace Frontier::unit_test::survivor
{
    class SurvivorTakeDamageTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SurvivorTakeDamageScenario>
    {
    };

    TEST_P(SurvivorTakeDamageTest, )
    {
        const auto& scenario = GetParam();

        Survivor survivor(0);
        survivor.takeDamage(scenario.inputs.damage);

        EXPECT_EQ(
            survivor.getHealth(),
            scenario.expected.health);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SurvivorTakeDamageTest,
        ::testing::ValuesIn(test_data::survivor_take_damage_scenarios),
        [](const ::testing::TestParamInfo<test_data::SurvivorTakeDamageScenario>& info)
        {
            return std::string(info.param.name);
        }
    );
}
