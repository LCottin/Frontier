
#include <gtest/gtest.h>

#include "NeedsSystem.hpp"
#include "NeedsSystem_on_survivor_created_tests.hpp"

namespace Frontier::unit_test::needs_system::test_data
{
    class NeedsSystemOnSurvivorCreatedTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::NeedsSystemOnSurvivorCreatedScenario>
    {
    };

    TEST_P(NeedsSystemOnSurvivorCreatedTest, )
    {
        const auto& scenario = GetParam();

        NeedsSystem needs_system;
        needs_system.onSurvivorCreated(scenario.inputs.survivor_id);

        EXPECT_THROW(
            needs_system.onSurvivorCreated(scenario.inputs.survivor_id),
            std::invalid_argument);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        NeedsSystemOnSurvivorCreatedTest,
        ::testing::ValuesIn(test_data::needs_system_on_survivor_created_scenarios),
        [](const ::testing::TestParamInfo<test_data::NeedsSystemOnSurvivorCreatedScenario>& info)
        {
            return std::string(info.param.name);
        }
    );
}
