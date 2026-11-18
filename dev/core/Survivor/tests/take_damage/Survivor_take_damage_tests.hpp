#ifndef __SURVIVOR_TAKE_DAMAGE_TESTS_HPP__
#define __SURVIVOR_TAKE_DAMAGE_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Survivor.hpp"

namespace frontier::unit_test::survivor::test_data
{
    namespace constants = frontier::core::survivor::constants;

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
            .expected   = {constants::INITIAL_HEALTH}
        },

        SurvivorTakeDamageScenario
        {
            .name       = "Take_minimal_damage",
            .inputs     = {1},
            .expected   = {constants::INITIAL_HEALTH - 1}
        },

        SurvivorTakeDamageScenario
        {
            .name       = "Take_half_life_damage",
            .inputs     = {constants::INITIAL_HEALTH / 2},
            .expected   = {constants::INITIAL_HEALTH / 2}
        },

        SurvivorTakeDamageScenario
        {
            .name       = "Take_maximal_damage",
            .inputs     = {constants::INITIAL_HEALTH},
            .expected   = {0}
        },

        SurvivorTakeDamageScenario
        {
            .name       = "Take_overkill_damage",
            .inputs     = {constants::INITIAL_HEALTH + 1},
            .expected   = {0}
        },
    };
}

#endif /* __SURVIVOR_TAKE_DAMAGE_TESTS_HPP__ */
