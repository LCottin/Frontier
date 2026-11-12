#ifndef __SURVIVOR_GET_HEALTH_TESTS_HPP__
#define __SURVIVOR_GET_HEALTH_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace frontier::unit_test::survivor::test_data
{
    struct SurvivorGetHealthExpected
    {
        std::uint8_t expected_health;
    };

    struct SurvivorGetHealthScenario
    {
        std::string_view           name;
        SurvivorGetHealthExpected  expected;
    };

    constexpr std::array survivor_get_health_scenarios
    {
        SurvivorGetHealthScenario
        {
            .name       = "Initial_health",
            .expected   = {100}
        },
    };
}

#endif /* __SURVIVOR_GET_HEALTH_TESTS_HPP__ */
