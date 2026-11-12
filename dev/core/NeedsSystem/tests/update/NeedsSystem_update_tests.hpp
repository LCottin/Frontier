#ifndef __NEEDS_SYSTEM_UPDATE_TESTS_HPP__
#define __NEEDS_SYSTEM_UPDATE_TESTS_HPP__

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <string_view>

namespace Frontier::unit_test::needs_system::test_data
{
    struct NeedsSystemUpdateSurvivorInput
    {
        std::uint32_t   id;
        std::uint8_t    initial_satiety;
        std::uint32_t   creation_tick;
    };

    struct NeedsSystemUpdateInputs
    {
        std::uint32_t                               updates;
        std::vector<NeedsSystemUpdateSurvivorInput> survivors;
    };

    struct NeedsSystemUpdateSurvivorExpected
    {
        std::uint32_t   tick;
        std::size_t     survivor_index;
        std::uint8_t    satiety;
        std::uint8_t    health;
    };

    struct NeedsSystemUpdateExpected
    {
        std::vector<NeedsSystemUpdateSurvivorExpected> survivors;
    };

    struct NeedsSystemUpdateScenario
    {
        std::string_view            name;
        NeedsSystemUpdateInputs     inputs;
        NeedsSystemUpdateExpected   expected;
    };

    inline const std::array needs_system_update_scenarios
    {
        NeedsSystemUpdateScenario
        {
            .name   = "Initial_state",
            .inputs =
            {
                .updates   = 0,
                .survivors = {{1, 100, 0}}
            },
            .expected =
            {{
                {0, 0, 100, 100}
            }}
        },

        NeedsSystemUpdateScenario
        {
            .name   = "Consume_satiety",
            .inputs =
            {
                .updates   = 200,
                .survivors = {{1, 100, 0}}
            },
            .expected =
            {{
                {99,  0, 100, 100},
                {100, 0, 99, 100},
                {199, 0, 99, 100},
                {200, 0, 98, 100}
            }}
        },

        NeedsSystemUpdateScenario
        {
            .name   = "Minimum_satiety",
            .inputs =
            {
                .updates   = 300,
                .survivors = {{1, 1, 0}}
            },
            .expected =
            {{
                {99,  0, 1, 100},
                {100, 0, 0, 100},
                {199, 0, 0, 99},
                {200, 0, 0, 99},
                {300, 0, 0, 98}
            }}
        },

        NeedsSystemUpdateScenario
        {
            .name   = "Starvation_damage",
            .inputs =
            {
                .updates   = 200,
                .survivors = {{1, 0, 0}}
            },
            .expected =
            {{
                {99,  0, 0, 100},
                {100, 0, 0, 99},
                {199, 0, 0, 99},
                {200, 0, 0, 98},
            }}
        },

        NeedsSystemUpdateScenario
        {
            .name   = "Independent_satiety_timers",
            .inputs =
            {
                .updates   = 150,
                .survivors =
                {
                    {1, 100, 0},
                    {2, 100, 50},
                }
            },
            .expected =
            {{
                {99,  0, 100, 100},
                {99,  1, 100, 100},
                {100, 0, 99, 100},
                {100, 1, 100, 100},
                {149, 0, 99, 100},
                {149, 1, 100, 100},
                {150, 0, 99, 100},
                {150, 1, 99, 100}
            }}
        },

        NeedsSystemUpdateScenario
        {
            .name   = "Independent_starvation_timers",
            .inputs =
            {
                .updates   = 150,
                .survivors =
                {
                    {1, 0, 0},
                    {2, 0, 50},
                }
            },
            .expected =
            {{
                {99,  0, 0, 100},
                {99,  1, 0, 100},
                {100, 0, 0, 99},
                {100, 1, 0, 100},
                {149, 0, 0, 99},
                {149, 1, 0, 100},
                {150, 0, 0, 99},
                {150, 1, 0, 99}
            }}
        },
    };
}

#endif /* __NEEDS_SYSTEM_UPDATE_TESTS_HPP__ */
