#include <gtest/gtest.h>

#include "CommandSystem.hpp"
#include "CommandSystem_get_status_name_tests.hpp"

namespace frontier::unit_test::command_system
{
    using frontier::core::command_system::getCommandStatusName;

    class CommandSystemGetStatusNameTest :
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::CommandSystemGetStatusNameScenario>
    {
    };

    TEST_P(CommandSystemGetStatusNameTest, )
    {
        const auto& scenario = GetParam();

        EXPECT_STREQ(
            getCommandStatusName(scenario.status),
            scenario.expected_name.data());
    }

    INSTANTIATE_TEST_SUITE_P(
        Scenarios,
        CommandSystemGetStatusNameTest,
        ::testing::ValuesIn(test_data::command_system_get_status_name_scenarios),
        [](const ::testing::TestParamInfo<test_data::CommandSystemGetStatusNameScenario> &scenario_info)
        {
            return std::string(scenario_info.param.name);
        });
}
