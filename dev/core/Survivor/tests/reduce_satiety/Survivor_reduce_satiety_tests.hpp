#ifndef __SURVIVOR_REDUCE_SATIETY_TESTS_HPP__
#define __SURVIVOR_REDUCE_SATIETY_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Survivor.hpp"

namespace frontier::unit_test::survivor::test_data
{
    namespace constants = frontier::core::survivor::constants;

    struct SurvivorReduceSatietyInputs
    {
        std::uint8_t amount;
    };

    struct SurvivorReduceSatietyExpected
    {
        std::uint8_t satiety;
    };

    struct SurvivorReduceSatietyScenario
    {
        std::string_view               name;
        SurvivorReduceSatietyInputs    inputs;
        SurvivorReduceSatietyExpected  expected;
    };

    constexpr std::array survivor_reduce_satiety_scenarios
    {
        SurvivorReduceSatietyScenario
        {
            .name       = "Initial_satiety",
            .inputs     = {0},
            .expected   = {constants::INITIAL_SATIETY}
        },

        SurvivorReduceSatietyScenario
        {
            .name       = "Reduce_minimal_amount",
            .inputs     = {1},
            .expected   = {constants::INITIAL_SATIETY - 1}
        },

        SurvivorReduceSatietyScenario
        {
            .name       = "Reduce_half_satiety",
            .inputs     = {constants::INITIAL_SATIETY / 2},
            .expected   = {constants::INITIAL_SATIETY / 2}
        },

        SurvivorReduceSatietyScenario
        {
            .name       = "Reduce_maximal_satiety",
            .inputs     = {constants::INITIAL_SATIETY},
            .expected   = {0}
        },

        SurvivorReduceSatietyScenario
        {
            .name       = "Reduce_overkill_satiety",
            .inputs     = {constants::INITIAL_SATIETY + 1},
            .expected   = {0}
        },
    };
}

#endif /* __SURVIVOR_REDUCE_SATIETY_TESTS_HPP__ */
