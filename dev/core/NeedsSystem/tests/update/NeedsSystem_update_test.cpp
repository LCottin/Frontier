
#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "NeedsSystem.hpp"
#include "NeedsSystem_update_tests.hpp"

namespace frontier::unit_test::needs_system
{
    using frontier::core::needs_system::NeedsSystem;
    using frontier::core::survivor::Survivor;

    class NeedsSystemUpdateTest:
        public ::testing::Test,
        public ::testing::WithParamInterface<test_data::NeedsSystemUpdateScenario>
    {
    };

    TEST_P(NeedsSystemUpdateTest, )
    {
        const auto& scenario = GetParam();

        std::vector<Survivor> survivors;
        survivors.reserve(scenario.inputs.survivors.size());

        for (const auto& input_survivor: scenario.inputs.survivors)
        {
            Survivor survivor(input_survivor.id, {0, 0});

            survivor.reduceSatiety(static_cast<std::uint8_t>(100U - input_survivor.initial_satiety));

            survivors.push_back(survivor);
        }

        NeedsSystem needs_system;

        std::vector<bool> registered(survivors.size(), false);

        /* Tick represents the number of updates already executed */
        for (std::uint32_t tick = 0; tick <= scenario.inputs.updates; tick++)
        {
            /* Register survivors at their respective creation ticks */
            for (std::size_t i = 0; i < survivors.size(); i++)
            {
                if ((registered[i] == false) && (scenario.inputs.survivors[i].creation_tick == tick))
                {
                    needs_system.onSurvivorCreated(survivors[i].getID());

                    registered[i] = true;
                }
            }

            /* Verify every checkpoint scheduled for this tick */
            for (const auto& survivor : scenario.expected.survivors)
            {
                if (survivor.tick == tick)
                {
                    const std::size_t index = survivor.survivor_index;

                    ASSERT_TRUE(registered[index]);

                    EXPECT_EQ(
                        survivors[index].getSatiety(),
                        survivor.satiety);

                    EXPECT_EQ(
                        survivors[index].getHealth(),
                        survivor.health);
                }
            }

            /* Execute the next simulation tick */
            if (tick < scenario.inputs.updates)
            {
                needs_system.update(survivors);
            }
        }
    }

    INSTANTIATE_TEST_SUITE_P
    (
        Scenarios,
        NeedsSystemUpdateTest,::testing::ValuesIn(test_data::needs_system_update_scenarios),
        [](const ::testing::TestParamInfo<test_data::NeedsSystemUpdateScenario>& scenario_info)
        {
            return std::string(scenario_info.param.name);
        }
    );
}
