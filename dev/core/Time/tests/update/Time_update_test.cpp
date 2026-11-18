
#include <gtest/gtest.h>

#include "Time.hpp"
#include "Time_update_tests.hpp"

namespace frontier::unit_test::time
{
    using frontier::core::time::Time;

    class TimeTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::TimeUpdateScenario>
    {
    };

    TEST_P(TimeTest, AdvancesCorrectly)
    {
        const auto& scenario = GetParam();

        Time time;

        for (std::uint64_t i = 0; i < scenario.inputs.ticks_to_add; ++i)
        {
            time.update();
        }

        EXPECT_EQ(time.getTick(), scenario.expected.expected_ticks);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        TimeTest,
        ::testing::ValuesIn(test_data::time_update_scenarios),
        [](const ::testing::TestParamInfo<test_data::TimeUpdateScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
