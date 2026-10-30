#ifndef __SURVIVOR_GET_POSITION_TESTS_HPP__
#define __SURVIVOR_GET_POSITION_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace Frontier::unit_test::survivor::test_data
{
    struct SurvivorGetPositionExpected
    {
        position_t expected_position;
    };

    struct SurvivorGetPositionScenario
    {
        std::string_view             name;
        SurvivorGetPositionExpected  expected;
    };

    constexpr std::array survivor_get_position_scenarios
    {
        SurvivorGetPositionScenario
        {
            .name       = "Initial_position",
            .expected   = {0, 0}
        },
    };
}

#endif /* __SURVIVOR_GET_POSITION_TESTS_HPP__ */
