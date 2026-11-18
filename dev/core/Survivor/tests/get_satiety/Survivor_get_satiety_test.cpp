#include <gtest/gtest.h>

#include "Survivor.hpp"
#include "Survivor_get_satiety_tests.hpp"

namespace frontier::unit_test::survivor
{
    using frontier::core::survivor::Survivor;

    class SurvivorGetSatietyTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SurvivorGetSatietyScenario>
    {
    };

    TEST_P(SurvivorGetSatietyTest, )
    {
        const auto& scenario = GetParam();

        Survivor survivor(0);

        EXPECT_EQ(
            survivor.getSatiety(),
            scenario.expected.expected_satiety);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SurvivorGetSatietyTest,
        ::testing::ValuesIn(test_data::survivor_get_satiety_scenarios),
        [](const ::testing::TestParamInfo<test_data::SurvivorGetSatietyScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
