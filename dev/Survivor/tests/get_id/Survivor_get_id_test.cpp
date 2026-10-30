#include <gtest/gtest.h>
#include <vector>

#include "Survivor.hpp"
#include "Survivor_get_id_tests.hpp"

namespace Frontier::unit_test::survivor
{
    class SurvivorGetIDTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::SurvivorGetIDScenario>
    {
    };

    TEST_P(SurvivorGetIDTest, )
    {
        const auto& scenario = GetParam();

        std::vector<Survivor> survivors(scenario.inputs.nb_survivors);

        for (std::uint16_t i = 0; i < scenario.inputs.nb_survivors; i++)
        {
            EXPECT_EQ(
                survivors[i].getID(),
                i);
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        SurvivorGetIDTest,
        ::testing::ValuesIn(test_data::survivor_get_id_scenarios),
        [](const ::testing::TestParamInfo<test_data::SurvivorGetIDScenario>& info)
        {
            return std::string(info.param.name);
        }
    );
}
