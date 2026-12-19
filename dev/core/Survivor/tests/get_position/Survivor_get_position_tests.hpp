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
    using frontier::core::survivor::precise_position_t;

    namespace world_constants = frontier::core::world::constants;

    struct SurvivorGetPositionInputs
    {
        bool       use_default;
        position_t position;
    };

    struct SurvivorGetPositionExpected
    {
        position_t         position;
        precise_position_t precise_position;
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
            .expected   = {{0, 0}, {500, 500}}
        },

        SurvivorGetPositionScenario
        {
            .name       = "Intermediate_position",
            .inputs     = {false, {world_constants::DEFAULT_WIDTH, world_constants::DEFAULT_HEIGHT}},
            .expected   =
            {
                {world_constants::DEFAULT_WIDTH, world_constants::DEFAULT_HEIGHT},
                {800500, 600500}
            }
        },

        SurvivorGetPositionScenario
        {
            .name       = "Maximal_position",
            .inputs     = {false, {world_constants::MAX_WIDTH, world_constants::MAX_HEIGHT}},
            .expected   =
            {
                {world_constants::MAX_WIDTH, world_constants::MAX_HEIGHT},
                {1920500, 1080500}
            }
        },

        SurvivorGetPositionScenario
        {
            .name       = "Default_position",
            .inputs     = {true, INITIAL_POSITION},
            .expected   = {INITIAL_POSITION, {50500, 50500}}
        },
    };
}

#endif /* __SURVIVOR_GET_POSITION_TESTS_HPP__ */
