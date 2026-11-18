#ifndef __SURVIVOR_IS_ALIVE_TESTS_HPP__
#define __SURVIVOR_IS_ALIVE_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Survivor.hpp"

namespace frontier::unit_test::survivor::test_data
{
    namespace constants = frontier::core::survivor::constants;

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
            .inputs     = {constants::INITIAL_HEALTH / 2},
            .expected   = {true}
        },

        SurvivorIsAliveScenario
        {
            .name       = "Take_maximal_damage",
            .inputs     = {constants::INITIAL_HEALTH},
            .expected   = {false}
        },

        SurvivorIsAliveScenario
        {
            .name       = "Take_overkill_damage",
            .inputs     = {constants::INITIAL_HEALTH + 1},
            .expected   = {false}
        },
    };
}

#endif /* __SURVIVOR_IS_ALIVE_TESTS_HPP__ */
