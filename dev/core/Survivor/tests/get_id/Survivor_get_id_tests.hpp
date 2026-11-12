#ifndef __SURVIVOR_GET_ID_TESTS_HPP__
#define __SURVIVOR_GET_ID_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace frontier::unit_test::survivor::test_data
{
    struct SurvivorGetIDInputs
    {
        std::uint16_t nb_survivors;
    };

    struct SurvivorGetIDScenario
    {
        std::string_view       name;
        SurvivorGetIDInputs    inputs;
    };

    constexpr std::array survivor_get_id_scenarios
    {
        SurvivorGetIDScenario
        {
            .name       = "Initial_id_minimal_survivor",
            .inputs     = {1},
        },
        SurvivorGetIDScenario
        {
            .name       = "Initial_id_intermediate_survivors",
            .inputs     = {UINT8_MAX},
        },
        SurvivorGetIDScenario
        {
            .name       = "Initial_id_more_survivors",
            .inputs     = {UINT16_MAX},
        },
    };
}

#endif /* __SURVIVOR_GET_ID_TESTS_HPP__ */
