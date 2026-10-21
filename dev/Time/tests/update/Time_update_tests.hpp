#ifndef __TIME_UPDATE_TESTS_HPP__
#define __TIME_UPDATE_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace Frontier::unit_test::time::test_data
{
    struct TimeUpdateInputs
    {
        std::uint64_t ticks_to_add;
    };

    struct TimeUpdateExpected
    {
        std::uint64_t expected_ticks;
    };

    struct TimeUpdateScenario
    {
        std::string_view    name;
        TimeUpdateInputs    inputs;
        TimeUpdateExpected  expected;
    };

    constexpr std::array<TimeUpdateScenario, 4> time_update_scenarios
    {
        TimeUpdateScenario
        {
            .name       = "ZeroTicks",
            .inputs     = {0},
            .expected   = {0}
        },
        TimeUpdateScenario
        {
            .name       = "SingleTick",
            .inputs     = {1},
            .expected   = {1}
        },
        TimeUpdateScenario
        {
            .name       = "MultipleTicks",
            .inputs     = {5},
            .expected   = {5}
        },
        TimeUpdateScenario
        {
            .name       = "LargeValue",
            .inputs     = {250000},
            .expected   = {250000}
        }
    };
}

#endif /* __TIME_UPDATE_TESTS_HPP__ */
