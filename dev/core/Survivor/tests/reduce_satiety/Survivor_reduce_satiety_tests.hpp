#ifndef __SURVIVOR_REDUCE_SATIETY_TESTS_HPP__
#define __SURVIVOR_REDUCE_SATIETY_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace frontier::unit_test::survivor::test_data
{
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
            .expected   = {100}
        },

        SurvivorReduceSatietyScenario
        {
            .name       = "Reduce_minimal_amount",
            .inputs     = {1},
            .expected   = {99}
        },

        SurvivorReduceSatietyScenario
        {
            .name       = "Reduce_half_satiety",
            .inputs     = {50},
            .expected   = {50}
        },

        SurvivorReduceSatietyScenario
        {
            .name       = "Reduce_maximal_satiety",
            .inputs     = {100},
            .expected   = {0}
        },

        SurvivorReduceSatietyScenario
        {
            .name       = "Reduce_overkill_satiety",
            .inputs     = {101},
            .expected   = {0}
        },
    };
}

#endif /* __SURVIVOR_REDUCE_SATIETY_TESTS_HPP__ */
