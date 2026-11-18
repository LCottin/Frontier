#ifndef __SURVIVOR_MOVE_TO_TESTS_HPP__
#define __SURVIVOR_MOVE_TO_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Survivor.hpp"
#include "World.hpp"

namespace frontier::unit_test::survivor::test_data
{
    using frontier::core::survivor::position_t;

    namespace world_constants = frontier::core::world::constants;

    struct SurvivorMoveToInputs
    {
        position_t  initial_position;
        position_t  final_position;
    };

    struct SurvivorMoveToExpected
    {
        position_t position;
    };

    struct SurvivorMoveToScenario
    {
        std::string_view        name;
        SurvivorMoveToInputs    inputs;
        SurvivorMoveToExpected  expected;
    };

    constexpr std::array survivor_move_to_scenarios
    {
        SurvivorMoveToScenario
        {
            .name       = "Do_not_move",
            .inputs     = {
                {world_constants::DEFAULT_WIDTH, world_constants::DEFAULT_HEIGHT},
                {world_constants::DEFAULT_WIDTH, world_constants::DEFAULT_HEIGHT}},
            .expected   = {{world_constants::DEFAULT_WIDTH, world_constants::DEFAULT_HEIGHT}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_up_by_one_minimal_range",
            .inputs     = {{0, 0}, {0, 1}},
            .expected   = {{0, 1}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_up_by_one_in_range",
            .inputs     = {{UINT8_MAX, UINT8_MAX}, {UINT8_MAX, UINT8_MAX + 1U}},
            .expected   = {{UINT8_MAX, UINT8_MAX + 1U}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_up_by_one_maximal_range",
            .inputs     = {{UINT32_MAX, UINT32_MAX - 1U}, {UINT32_MAX, UINT32_MAX}},
            .expected   = {{UINT32_MAX, UINT32_MAX}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_up_by_multiple_steps",
            .inputs     = {{10, 10}, {10, 15}},
            .expected   = {{10, 15}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_down_by_one_minimal_range",
            .inputs     = {{0, 1}, {0, 0}},
            .expected   = {{0, 0}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_down_by_one_in_range",
            .inputs     = {{UINT8_MAX, UINT8_MAX + 1U}, {UINT8_MAX, UINT8_MAX}},
            .expected   = {{UINT8_MAX, UINT8_MAX}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_down_by_one_maximal_range",
            .inputs     = {{UINT32_MAX, UINT32_MAX}, {UINT32_MAX, UINT32_MAX - 1U}},
            .expected   = {{UINT32_MAX, UINT32_MAX - 1U}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_down_by_multiple_steps",
            .inputs     = {{10, 15}, {10, 10}},
            .expected   = {{10, 10}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_left_by_one_minimal_range",
            .inputs     = {{1, 0}, {0, 0}},
            .expected   = {{0, 0}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_left_by_one_in_range",
            .inputs     = {{UINT8_MAX + 1U, UINT8_MAX}, {UINT8_MAX, UINT8_MAX}},
            .expected   = {{UINT8_MAX, UINT8_MAX}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_left_by_one_maximal_range",
            .inputs     = {{UINT32_MAX, UINT32_MAX}, {UINT32_MAX - 1U, UINT32_MAX}},
            .expected   = {{UINT32_MAX - 1U, UINT32_MAX}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_left_by_multiple_steps",
            .inputs     = {{15, 10}, {10, 10}},
            .expected   = {{10, 10}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_right_by_one_minimal_range",
            .inputs     = {{0, 0}, {1, 0}},
            .expected   = {{1, 0}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_right_by_one_in_range",
            .inputs     = {{UINT8_MAX, UINT8_MAX}, {UINT8_MAX + 1U, UINT8_MAX}},
            .expected   = {{UINT8_MAX + 1U, UINT8_MAX}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_right_by_one_maximal_range",
            .inputs     = {{UINT32_MAX - 1U, UINT32_MAX}, {UINT32_MAX, UINT32_MAX}},
            .expected   = {{UINT32_MAX, UINT32_MAX}}
        },

        SurvivorMoveToScenario
        {
            .name       = "Move_right_by_multiple_steps",
            .inputs     = {{10, 10}, {15, 10}},
            .expected   = {{15, 10}}
        }
    };
};

#endif /* __SURVIVOR_MOVE_TO_TESTS_HPP__ */
