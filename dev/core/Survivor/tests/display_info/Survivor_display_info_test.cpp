#include <gtest/gtest.h>
#include <sstream>

#include "Survivor.hpp"
#include "Survivor_display_info_tests.hpp"

namespace frontier::unit_test::survivor
{
    using frontier::core::survivor::Survivor;

    class SurvivorDisplayInfoTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SurvivorDisplayInfoScenario>
    {
    };

    TEST_P(SurvivorDisplayInfoTest, )
    {
        const auto& scenario = GetParam();

        Survivor survivor(scenario.inputs.id);
        survivor.takeDamage(scenario.inputs.damage);
        survivor.reduceSatiety(scenario.inputs.reduce_satiety);
        survivor.moveTo(scenario.inputs.position);

        std::stringstream output;
        survivor.displayInfo(output);

        EXPECT_EQ(
            output.str(),
            scenario.expected.info_display);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SurvivorDisplayInfoTest,
        ::testing::ValuesIn(test_data::survivor_display_info_scenarios),
        [](const ::testing::TestParamInfo<test_data::SurvivorDisplayInfoScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
