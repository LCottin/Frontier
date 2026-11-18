#ifndef __SURVIVOR_DISPLAY_INFO_TESTS_HPP__
#define __SURVIVOR_DISPLAY_INFO_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Survivor.hpp"
#include "World.hpp"

namespace frontier::unit_test::survivor::test_data
{
    using frontier::core::survivor::position_t;
    using frontier::core::survivor::survivorID_t;

    namespace constants       = frontier::core::survivor::constants;
    namespace world_constants = frontier::core::world::constants;

    struct SurvivorDisplayInfoInputs
    {
        survivorID_t id;
        position_t   position;
        std::uint8_t reduce_satiety;
        std::uint8_t damage;
    };

    struct SurvivorDisplayInfoExpected
    {
        std::string_view info_display;
    };

    struct SurvivorDisplayInfoScenario
    {
        std::string_view             name;
        SurvivorDisplayInfoInputs    inputs;
        SurvivorDisplayInfoExpected  expected;
    };

    constexpr std::array survivor_display_info_scenarios
    {
        SurvivorDisplayInfoScenario
        {
            .name       = "Initial_display",
            .inputs     = {0, {0, 0}, 0, 0},
            .expected   =
            {
                .info_display = "Survivor ID: 0 | Position: (0, 0) | Satiety: 100 | Health: 100",
            }
        },

        SurvivorDisplayInfoScenario
        {
            .name       = "Change_id_display",
            .inputs     = {100, {0, 0}, 0, 0},
            .expected   =
            {
                .info_display = "Survivor ID: 100 | Position: (0, 0) | Satiety: 100 | Health: 100",
            }
        },

        SurvivorDisplayInfoScenario
        {
            .name       = "Move_display",
            .inputs     = {0, {world_constants::DEFAULT_WIDTH, world_constants::DEFAULT_HEIGHT}, 0, 0},
            .expected   =
            {
                .info_display = "Survivor ID: 0 | Position: (800, 600) | Satiety: 100 | Health: 100",
            }
        },

        SurvivorDisplayInfoScenario
        {
            .name       = "Satiety_display",
            .inputs     = {0, {0, 0}, static_cast<std::uint8_t>(constants::INITIAL_SATIETY / 2), 0},
            .expected   =
            {
                .info_display = "Survivor ID: 0 | Position: (0, 0) | Satiety: 50 | Health: 100",
            }
        },

        SurvivorDisplayInfoScenario
        {
            .name       = "Damage_display",
            .inputs     = {0, {0, 0}, 0, static_cast<std::uint8_t>(constants::INITIAL_HEALTH / 2)},
            .expected   =
            {
                .info_display = "Survivor ID: 0 | Position: (0, 0) | Satiety: 100 | Health: 50",
            }
        },
    };
}

#endif /* __SURVIVOR_DISPLAY_INFO_TESTS_HPP__ */
