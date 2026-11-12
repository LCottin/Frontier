#ifndef __SURVIVOR_IS_ALIVE_TESTS_HPP__
#define __SURVIVOR_IS_ALIVE_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace Frontier::unit_test::survivor::test_data
{
    struct SurvivorIsAliveInputs
    {
        std::uint8_t damage;
    };

    struct SurvivorIsAliveExpected
    {
        bool isAlive;
    };

    struct SurvivorIsAliveScenario
    {
        std::string_view         name;
        SurvivorIsAliveInputs    inputs;
        SurvivorIsAliveExpected  expected;
    };

    constexpr std::array survivor_is_alive_scenarios
    {
        SurvivorIsAliveScenario
        {
            .name       = "Initial_health",
            .inputs     = {0},
            .expected   = {true}
        },

        SurvivorIsAliveScenario
        {
            .name       = "Take_minimal_damage",
            .inputs     = {1},
            .expected   = {true}
        },

        SurvivorIsAliveScenario
        {
            .name       = "Take_half_life_damage",
            .inputs     = {50},
            .expected   = {true}
        },

        SurvivorIsAliveScenario
        {
            .name       = "Take_maximal_damage",
            .inputs     = {100},
            .expected   = {false}
        },

        SurvivorIsAliveScenario
        {
            .name       = "Take_overkill_damage",
            .inputs     = {101},
            .expected   = {false}
        },
    };
}

#endif /* __SURVIVOR_IS_ALIVE_TESTS_HPP__ */
