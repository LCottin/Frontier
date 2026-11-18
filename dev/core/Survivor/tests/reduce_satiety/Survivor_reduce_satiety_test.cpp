#include <gtest/gtest.h>

#include "Survivor.hpp"
#include "Survivor_reduce_satiety_tests.hpp"

namespace frontier::unit_test::survivor
{
    using frontier::core::survivor::Survivor;

    class SurvivorReduceSatietyTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SurvivorReduceSatietyScenario>
    {
    };

    TEST_P(SurvivorReduceSatietyTest, )
    {
        const auto& scenario = GetParam();

        Survivor survivor(0);
        survivor.reduceSatiety(scenario.inputs.amount);

        EXPECT_EQ(
            survivor.getSatiety(),
            scenario.expected.satiety);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SurvivorReduceSatietyTest,
        ::testing::ValuesIn(test_data::survivor_reduce_satiety_scenarios),
        [](const ::testing::TestParamInfo<test_data::SurvivorReduceSatietyScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
