#ifndef __SURVIVOR_GET_POSITION_TESTS_HPP__
#define __SURVIVOR_GET_POSITION_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Survivor.hpp"
#include "World.hpp"

namespace frontier::unit_test::survivor::test_data
{
    using frontier::core::survivor::constants::INITIAL_POSITION;
    using frontier::core::survivor::position_t;

    namespace world_constants = frontier::core::world::constants;

    struct SurvivorGetPositionInputs
    {
        bool       use_default;
        position_t position;
    };

    struct SurvivorGetPositionExpected
    {
        position_t position;
    };

    struct SurvivorGetPositionScenario
    {
        std::string_view             name;
        SurvivorGetPositionInputs    inputs;
        SurvivorGetPositionExpected  expected;
    };

    constexpr std::array survivor_get_position_scenarios
    {
        SurvivorGetPositionScenario
        {
            .name       = "Minimal_position",
            .inputs     = {false, {0, 0}},
            .expected   = {{0, 0}}
        },

        SurvivorGetPositionScenario
        {
            .name       = "Intermediate_position",
            .inputs     = {false, {world_constants::DEFAULT_WIDTH, world_constants::DEFAULT_HEIGHT}},
            .expected   = {{world_constants::DEFAULT_WIDTH, world_constants::DEFAULT_HEIGHT}}
        },

        SurvivorGetPositionScenario
        {
            .name       = "Maximal_position",
            .inputs     = {false, {world_constants::MAX_WIDTH, world_constants::MAX_HEIGHT}},
            .expected   = {{world_constants::MAX_WIDTH, world_constants::MAX_HEIGHT}}
        },

        SurvivorGetPositionScenario
        {
            .name       = "Default_position",
            .inputs     = {true, INITIAL_POSITION},
            .expected   = {INITIAL_POSITION}
        },
    };
}

#endif /* __SURVIVOR_GET_POSITION_TESTS_HPP__ */
