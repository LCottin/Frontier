#ifndef __NEEDS_SYSTEM_ON_SURVIVOR_REMOVED_TESTS_HPP__
#define __NEEDS_SYSTEM_ON_SURVIVOR_REMOVED_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Survivor.hpp"

namespace frontier::unit_test::needs_system::test_data
{
    using frontier::core::survivor::survivorID_t;

    struct NeedsSystemOnSurvivorRemovedInputs
    {
        survivorID_t    survivor_id;
    };

    struct NeedsSystemOnSurvivorRemovedScenario
    {
        std::string_view                    name;
        NeedsSystemOnSurvivorRemovedInputs  inputs;
    };

    constexpr std::array needs_system_on_survivor_removed_scenarios
    {
        NeedsSystemOnSurvivorRemovedScenario
        {
            .name   = "Minimal_survivor_id",
            .inputs =
            {
                .survivor_id = 0
            },
        },

        NeedsSystemOnSurvivorRemovedScenario
        {
            .name   = "Intermediate_survivor_id",
            .inputs =
            {
                .survivor_id = UINT16_MAX
            },
        },

        NeedsSystemOnSurvivorRemovedScenario
        {
            .name   = "Maximal_survivor_id",
            .inputs =
            {
                .survivor_id = UINT32_MAX
            },
        },
    };
}

#endif /* __NEEDS_SYSTEM_ON_SURVIVOR_REMOVED_TESTS_HPP__ */
