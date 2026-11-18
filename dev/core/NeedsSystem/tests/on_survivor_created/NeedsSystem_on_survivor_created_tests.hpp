#ifndef __NEEDS_SYSTEM_ON_SURVIVOR_CREATED_TESTS_HPP__
#define __NEEDS_SYSTEM_ON_SURVIVOR_CREATED_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Survivor.hpp"

namespace frontier::unit_test::needs_system::test_data
{
    using frontier::core::survivor::survivorID_t;

    struct NeedsSystemOnSurvivorCreatedInputs
    {
        survivorID_t    survivor_id;
    };

    struct NeedsSystemOnSurvivorCreatedScenario
    {
        std::string_view                    name;
        NeedsSystemOnSurvivorCreatedInputs  inputs;
    };

    constexpr std::array needs_system_on_survivor_created_scenarios
    {
        NeedsSystemOnSurvivorCreatedScenario
        {
            .name   = "Minimal_survivor_id",
            .inputs =
            {
                .survivor_id = 0
            },
        },

        NeedsSystemOnSurvivorCreatedScenario
        {
            .name   = "Intermediate_survivor_id",
            .inputs =
            {
                .survivor_id = UINT16_MAX
            },
        },

        NeedsSystemOnSurvivorCreatedScenario
        {
            .name   = "Maximal_survivor_id",
            .inputs =
            {
                .survivor_id = UINT32_MAX
            },
        },
    };
}

#endif /* __NEEDS_SYSTEM_ON_SURVIVOR_CREATED_TESTS_HPP__ */
