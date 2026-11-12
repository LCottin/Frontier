#ifndef __SURVIVOR_GET_SATIETY_TESTS_HPP__
#define __SURVIVOR_GET_SATIETY_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace frontier::unit_test::survivor::test_data
{
    struct SurvivorGetSatietyExpected
    {
        std::uint8_t expected_satiety;
    };

    struct SurvivorGetSatietyScenario
    {
        std::string_view            name;
        SurvivorGetSatietyExpected  expected;
    };

    constexpr std::array survivor_get_satiety_scenarios
    {
        SurvivorGetSatietyScenario
        {
            .name       = "Initial_satiety",
            .expected   = {100}
        },
    };
}

#endif /* __SURVIVOR_GET_SATIETY_TESTS_HPP__ */
