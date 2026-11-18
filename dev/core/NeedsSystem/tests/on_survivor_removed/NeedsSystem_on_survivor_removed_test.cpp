
#include <gtest/gtest.h>

#include "NeedsSystem.hpp"
#include "NeedsSystem_on_survivor_removed_tests.hpp"

namespace frontier::unit_test::needs_system::test_data
{
    using frontier::core::needs_system::NeedsSystem;
    using frontier::core::survivor::Survivor;

    class NeedsSystemOnSurvivorRemovedTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::NeedsSystemOnSurvivorRemovedScenario>
    {
    };

    TEST_P(NeedsSystemOnSurvivorRemovedTest, )
    {
        const auto& scenario = GetParam();

        NeedsSystem needs_system;
        needs_system.onSurvivorCreated(scenario.inputs.survivor_id);
        needs_system.onSurvivorRemoved(scenario.inputs.survivor_id);

        EXPECT_THROW(
            needs_system.onSurvivorRemoved(scenario.inputs.survivor_id),
            std::invalid_argument);
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        NeedsSystemOnSurvivorRemovedTest,
        ::testing::ValuesIn(test_data::needs_system_on_survivor_removed_scenarios),
        [](const ::testing::TestParamInfo<test_data::NeedsSystemOnSurvivorRemovedScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
