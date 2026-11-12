#ifndef __SURVIVOR_TAKE_DAMAGE_TESTS_HPP__
#define __SURVIVOR_TAKE_DAMAGE_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace Frontier::unit_test::survivor::test_data
{
    struct SurvivorTakeDamageInputs
    {
        std::uint8_t damage;
    };

    struct SurvivorTakeDamageExpected
    {
        std::uint8_t health;
    };

    struct SurvivorTakeDamageScenario
    {
        std::string_view            name;
        SurvivorTakeDamageInputs    inputs;
        SurvivorTakeDamageExpected  expected;
    };

    constexpr std::array survivor_take_damage_scenarios
    {
        SurvivorTakeDamageScenario
        {
            .name       = "Initial_health",
            .inputs     = {0},
            .expected   = {100}
        },

        SurvivorTakeDamageScenario
        {
            .name       = "Take_minimal_damage",
            .inputs     = {1},
            .expected   = {99}
        },

        SurvivorTakeDamageScenario
        {
            .name       = "Take_half_life_damage",
            .inputs     = {50},
            .expected   = {50}
        },

        SurvivorTakeDamageScenario
        {
            .name       = "Take_maximal_damage",
            .inputs     = {100},
            .expected   = {0}
        },

        SurvivorTakeDamageScenario
        {
            .name       = "Take_overkill_damage",
            .inputs     = {101},
            .expected   = {0}
        },
    };
}

#endif /* __SURVIVOR_TAKE_DAMAGE_TESTS_HPP__ */
