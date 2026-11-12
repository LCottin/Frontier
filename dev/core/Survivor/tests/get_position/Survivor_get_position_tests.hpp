#ifndef __SURVIVOR_GET_POSITION_TESTS_HPP__
#define __SURVIVOR_GET_POSITION_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Survivor.hpp"

namespace frontier::unit_test::survivor::test_data
{
    using frontier::core::survivor::position_t;

    struct SurvivorGetPositionInputs
    {
        bool       use_default;
        position_t position;
    };

    struct SurvivorGetPositionExpected
    {
        position_t position;
    };

    struct SurvivorGetPositionScenario
    {
        std::string_view             name;
        SurvivorGetPositionInputs    inputs;
        SurvivorGetPositionExpected  expected;
    };

    constexpr std::array survivor_get_position_scenarios
    {
        SurvivorGetPositionScenario
        {
            .name       = "Minimal_position",
            .inputs     = {false, 0, 0},
            .expected   = {0, 0}
        },

        SurvivorGetPositionScenario
        {
            .name       = "Intermediate_position",
            .inputs     = {false, 800, 600},
            .expected   = {800, 600}
        },

        SurvivorGetPositionScenario
        {
            .name       = "Maximal_position",
            .inputs     = {false, 1920, 1080},
            .expected   = {1920, 1080}
        },

        SurvivorGetPositionScenario
        {
            .name       = "Default_position",
            .inputs     = {true},
            .expected   = {0, 0}
        },
    };
}

#endif /* __SURVIVOR_GET_POSITION_TESTS_HPP__ */
