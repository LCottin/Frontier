#ifndef __NEEDS_SYSTEM_UPDATE_TESTS_HPP__
#define __NEEDS_SYSTEM_UPDATE_TESTS_HPP__

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <string_view>

#include "NeedsSystem.hpp"
#include "Survivor.hpp"

namespace frontier::unit_test::needs_system::test_data
{
    namespace needs_constants = frontier::core::needs_system::constants;
    namespace survivor_constants = frontier::core::survivor::constants;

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
                .survivors = {{1, survivor_constants::INITIAL_SATIETY, 0}}
            },
            .expected =
            {{
                {0, 0, survivor_constants::INITIAL_SATIETY, survivor_constants::INITIAL_HEALTH}
            }}
        },

        NeedsSystemUpdateScenario
        {
            .name   = "Consume_satiety",
            .inputs =
            {
                .updates   = 2 * needs_constants::NEED_DECAY_INTERVAL,
                .survivors = {{1, survivor_constants::INITIAL_SATIETY, 0}}
            },
            .expected =
            {{
                {needs_constants::NEED_DECAY_INTERVAL - needs_constants::TIMER_STEP, 0, survivor_constants::INITIAL_SATIETY, survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_SATIETY - needs_constants::NEED_DECAY_AMOUNT), survivor_constants::INITIAL_HEALTH},
                {2 * needs_constants::NEED_DECAY_INTERVAL - needs_constants::TIMER_STEP, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_SATIETY - needs_constants::NEED_DECAY_AMOUNT), survivor_constants::INITIAL_HEALTH},
                {2 * needs_constants::NEED_DECAY_INTERVAL, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_SATIETY - 2 * needs_constants::NEED_DECAY_AMOUNT), survivor_constants::INITIAL_HEALTH}
            }}
        },

        NeedsSystemUpdateScenario
        {
            .name   = "Minimum_satiety",
            .inputs =
            {
                .updates   = 3 * needs_constants::NEED_DECAY_INTERVAL,
                .survivors = {{1, 1, 0}}
            },
            .expected =
            {{
                {needs_constants::NEED_DECAY_INTERVAL - needs_constants::TIMER_STEP, 0, needs_constants::NEED_DECAY_AMOUNT, survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL, 0, 0, survivor_constants::INITIAL_HEALTH},
                {2 * needs_constants::NEED_DECAY_INTERVAL - needs_constants::TIMER_STEP, 0, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_HEALTH - needs_constants::NEED_DECAY_AMOUNT)},
                {2 * needs_constants::NEED_DECAY_INTERVAL, 0, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_HEALTH - needs_constants::NEED_DECAY_AMOUNT)},
                {3 * needs_constants::NEED_DECAY_INTERVAL, 0, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_HEALTH - 2 * needs_constants::NEED_DECAY_AMOUNT)}
            }}
        },

        NeedsSystemUpdateScenario
        {
            .name   = "Starvation_damage",
            .inputs =
            {
                .updates   = 2 * needs_constants::NEED_DECAY_INTERVAL,
                .survivors = {{1, 0, 0}}
            },
            .expected =
            {{
                {needs_constants::NEED_DECAY_INTERVAL - needs_constants::TIMER_STEP, 0, 0, survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL, 0, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_HEALTH - needs_constants::NEED_DECAY_AMOUNT)},
                {2 * needs_constants::NEED_DECAY_INTERVAL - needs_constants::TIMER_STEP, 0, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_HEALTH - needs_constants::NEED_DECAY_AMOUNT)},
                {2 * needs_constants::NEED_DECAY_INTERVAL, 0, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_HEALTH - 2 * needs_constants::NEED_DECAY_AMOUNT)},
            }}
        },

        NeedsSystemUpdateScenario
        {
            .name   = "Independent_satiety_timers",
            .inputs =
            {
                .updates   = needs_constants::NEED_DECAY_INTERVAL + needs_constants::NEED_DECAY_INTERVAL / 2,
                .survivors =
                {
                    {1, survivor_constants::INITIAL_SATIETY, 0},
                    {2, survivor_constants::INITIAL_SATIETY, needs_constants::NEED_DECAY_INTERVAL / 2},
                }
            },
            .expected =
            {{
                {needs_constants::NEED_DECAY_INTERVAL - needs_constants::TIMER_STEP, 0, survivor_constants::INITIAL_SATIETY, survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL - needs_constants::TIMER_STEP, 1, survivor_constants::INITIAL_SATIETY, survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_SATIETY - needs_constants::NEED_DECAY_AMOUNT), survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL, 1, survivor_constants::INITIAL_SATIETY, survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL + needs_constants::NEED_DECAY_INTERVAL / 2 - needs_constants::TIMER_STEP, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_SATIETY - needs_constants::NEED_DECAY_AMOUNT), survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL + needs_constants::NEED_DECAY_INTERVAL / 2 - needs_constants::TIMER_STEP, 1, survivor_constants::INITIAL_SATIETY, survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL + needs_constants::NEED_DECAY_INTERVAL / 2, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_SATIETY - needs_constants::NEED_DECAY_AMOUNT), survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL + needs_constants::NEED_DECAY_INTERVAL / 2, 1, static_cast<std::uint8_t>(survivor_constants::INITIAL_SATIETY - needs_constants::NEED_DECAY_AMOUNT), survivor_constants::INITIAL_HEALTH}
            }}
        },

        NeedsSystemUpdateScenario
        {
            .name   = "Independent_starvation_timers",
            .inputs =
            {
                .updates   = needs_constants::NEED_DECAY_INTERVAL + needs_constants::NEED_DECAY_INTERVAL / 2,
                .survivors =
                {
                    {1, 0, 0},
                    {2, 0, needs_constants::NEED_DECAY_INTERVAL / 2},
                }
            },
            .expected =
            {{
                {needs_constants::NEED_DECAY_INTERVAL - needs_constants::TIMER_STEP, 0, 0, survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL - needs_constants::TIMER_STEP, 1, 0, survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL, 0, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_HEALTH - needs_constants::NEED_DECAY_AMOUNT)},
                {needs_constants::NEED_DECAY_INTERVAL, 1, 0, survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL + needs_constants::NEED_DECAY_INTERVAL / 2 - needs_constants::TIMER_STEP, 0, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_HEALTH - needs_constants::NEED_DECAY_AMOUNT)},
                {needs_constants::NEED_DECAY_INTERVAL + needs_constants::NEED_DECAY_INTERVAL / 2 - needs_constants::TIMER_STEP, 1, 0, survivor_constants::INITIAL_HEALTH},
                {needs_constants::NEED_DECAY_INTERVAL + needs_constants::NEED_DECAY_INTERVAL / 2, 0, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_HEALTH - needs_constants::NEED_DECAY_AMOUNT)},
                {needs_constants::NEED_DECAY_INTERVAL + needs_constants::NEED_DECAY_INTERVAL / 2, 1, 0, static_cast<std::uint8_t>(survivor_constants::INITIAL_HEALTH - needs_constants::NEED_DECAY_AMOUNT)}
            }}
        },
    };
}

#endif /* __NEEDS_SYSTEM_UPDATE_TESTS_HPP__ */
