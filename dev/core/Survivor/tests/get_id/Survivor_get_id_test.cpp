#include <gtest/gtest.h>
#include <vector>

#include "Survivor.hpp"
#include "Survivor_get_id_tests.hpp"

namespace frontier::unit_test::survivor
{
    using frontier::core::survivor::Survivor;

    class SurvivorGetIDTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SurvivorGetIDScenario>
    {
    };

    TEST_P(SurvivorGetIDTest, )
    {
        const auto& scenario = GetParam();

        for (std::uint16_t i = 0; i < scenario.inputs.nb_survivors; i++)
        {
            Survivor survivor(i);

            EXPECT_EQ(
                survivor.getID(),
                i);
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SurvivorGetIDTest,
        ::testing::ValuesIn(test_data::survivor_get_id_scenarios),
        [](const ::testing::TestParamInfo<test_data::SurvivorGetIDScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
