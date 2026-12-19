#ifndef __MOVEMENT_SYSTEM_ADVANCE_TESTS_HPP__
#define __MOVEMENT_SYSTEM_ADVANCE_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "MovementSystem.hpp"

namespace frontier::unit_test::movement_system::test_data
{
    using frontier::core::movement_system::Direction;
    using frontier::core::survivor::position_t;
    using frontier::core::survivor::precise_position_t;

    struct MovementSystemAdvanceInputs
    {
        precise_position_t position;
        Direction         direction;
        bool              water_cell_is_set = false;
        position_t        water_cell        = {0U, 0U};
    };

    struct MovementSystemAdvanceExpected
    {
        bool              moved;
        precise_position_t position;
    };

    struct MovementSystemAdvanceScenario
    {
        std::string_view                 name;
        MovementSystemAdvanceInputs      inputs;
        MovementSystemAdvanceExpected   expected;
    };

    constexpr std::array movement_system_advance_scenarios
    {
        MovementSystemAdvanceScenario
        {
            .name = "Move_north_one_tick",
            .inputs = {{2500, 2500}, Direction::NORTH},
            .expected = {true, {2500, 1500}}
        },
        MovementSystemAdvanceScenario
        {
            .name = "Move_south_one_tick",
            .inputs = {{2500, 2500}, Direction::SOUTH},
            .expected = {true, {2500, 3500}}
        },
        MovementSystemAdvanceScenario
        {
            .name = "Move_east_one_tick",
            .inputs = {{2500, 2500}, Direction::EAST},
            .expected = {true, {3500, 2500}}
        },
        MovementSystemAdvanceScenario
        {
            .name = "Move_west_one_tick",
            .inputs = {{2500, 2500}, Direction::WEST},
            .expected = {true, {1500, 2500}}
        },
        MovementSystemAdvanceScenario
        {
            .name = "Move_north_east_one_tick",
            .inputs = {{2500, 2500}, Direction::NORTH_EAST},
            .expected = {true, {3207, 1793}}
        },
        MovementSystemAdvanceScenario
        {
            .name = "Move_north_west_one_tick",
            .inputs = {{2500, 2500}, Direction::NORTH_WEST},
            .expected = {true, {1793, 1793}}
        },
        MovementSystemAdvanceScenario
        {
            .name = "Move_south_east_one_tick",
            .inputs = {{2500, 2500}, Direction::SOUTH_EAST},
            .expected = {true, {3207, 3207}}
        },
        MovementSystemAdvanceScenario
        {
            .name = "Move_south_west_one_tick",
            .inputs = {{2500, 2500}, Direction::SOUTH_WEST},
            .expected = {true, {1793, 3207}}
        },
        MovementSystemAdvanceScenario
        {
            .name = "Stop_at_water_edge",
            .inputs =
            {
                .position = {500, 500},
                .direction = Direction::SOUTH,
                .water_cell_is_set = true,
                .water_cell = {0U, 1U}
            },
            .expected = {true, {500, 750}}
        },
        MovementSystemAdvanceScenario
        {
            .name = "Clamp_to_west_world_boundary",
            .inputs = {{500, 500}, Direction::WEST},
            .expected = {true, {250, 500}}
        },
        MovementSystemAdvanceScenario
        {
            .name = "Slide_north_along_water_wall",
            .inputs =
            {
                .position = {1500, 1500},
                .direction = Direction::NORTH_EAST,
                .water_cell_is_set = true,
                .water_cell = {2U, 1U}
            },
            .expected = {true, {1750, 793}}
        },
        MovementSystemAdvanceScenario
        {
            .name = "Invalid_direction_does_not_move",
            .inputs = {{2500, 2500}, static_cast<Direction>(255)},
            .expected = {false, {2500, 2500}}
        }
    };
}

#endif /* __MOVEMENT_SYSTEM_ADVANCE_TESTS_HPP__ */
