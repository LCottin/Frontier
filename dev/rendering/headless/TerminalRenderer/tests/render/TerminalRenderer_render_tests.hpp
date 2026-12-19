#ifndef __TERMINAL_RENDERER_RENDER_TESTS_HPP__
#define __TERMINAL_RENDERER_RENDER_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "World.hpp"

namespace frontier::unit_test::terminal_render::test_data
{
    using frontier::core::world::seed_t;

    namespace world_constants = frontier::core::world::constants;

    struct TerminalRendererInputs
    {
        std::uint64_t world_width;
        std::uint64_t world_height;
        seed_t        world_seed;
        bool          verify_survivor_resources = false;
    };

    struct TerminalRendererExpected
    {
        std::string_view tag_world_size;
        std::string_view tag_world_seed;
        std::string_view tag_world_legend;
        std::string_view tag_world_resources;
        std::string_view tag_world_survivors;
        std::string_view tag_world_S;
        std::string_view tag_world_ID;
        std::string_view tag_world_health;
        std::string_view tag_world_satiety;
        std::string_view tag_survivor_inventory;
        std::string_view tag_survivor_resources;
    };

    struct TerminalRendererScenario
    {
        std::string_view          name;
        TerminalRendererInputs    inputs;
        TerminalRendererExpected  expected;
    };

    constexpr std::array terminal_renderer_render_scenarios
    {
        TerminalRendererScenario
        {
            .name   = "Minimal_world",
            .inputs =
            {
                .world_width  = world_constants::MIN_WIDTH,
                .world_height = world_constants::MIN_HEIGHT,
                .world_seed   = world_constants::DEFAULT_SEED
            },
            .expected =
            {
                .tag_world_size      = "World:",
                .tag_world_seed      = "Seed:",
                .tag_world_legend    = "Legend:",
                .tag_world_resources = "Resources:",
                .tag_world_survivors = "Survivors:",
                .tag_world_S         = "S",
                .tag_world_ID        = "ID:",
                .tag_world_health    = "Health:",
                .tag_world_satiety   = "Satiety:",
                .tag_survivor_inventory = "Inventory:",
                .tag_survivor_resources = "Available resources:",
            }
        },
        TerminalRendererScenario
        {
            .name   = "Intermediate_world",
            .inputs =
            {
                .world_width  = world_constants::DEFAULT_HEIGHT,
                .world_height = world_constants::DEFAULT_WIDTH,
                .world_seed   = UINT32_MAX/2
            },
            .expected =
            {
                .tag_world_size      = "World:",
                .tag_world_seed      = "Seed:",
                .tag_world_legend    = "Legend:",
                .tag_world_resources = "Resources:",
                .tag_world_survivors = "Survivors:",
                .tag_world_S         = "S",
                .tag_world_ID        = "ID:",
                .tag_world_health    = "Health:",
                .tag_world_satiety   = "Satiety:",
                .tag_survivor_inventory = "Inventory:",
                .tag_survivor_resources = "Available resources:",
            }
        },
        TerminalRendererScenario
        {
            .name   = "Maximal_world",
            .inputs =
            {
                .world_width  = world_constants::MAX_WIDTH,
                .world_height = world_constants::MAX_HEIGHT,
                .world_seed   = UINT32_MAX
            },
            .expected =
            {
                .tag_world_size      = "World:",
                .tag_world_seed      = "Seed:",
                .tag_world_legend    = "Legend:",
                .tag_world_resources = "Resources:",
                .tag_world_survivors = "Survivors:",
                .tag_world_S         = "S",
                .tag_world_ID        = "ID:",
                .tag_world_health    = "Health:",
                .tag_world_satiety   = "Satiety:",
                .tag_survivor_inventory = "Inventory:",
                .tag_survivor_resources = "Available resources:",
            }
        },
        TerminalRendererScenario
        {
            .name   = "Survivor_cell_resources",
            .inputs =
            {
                .world_width  = world_constants::MIN_WIDTH,
                .world_height = world_constants::MIN_HEIGHT,
                .world_seed   = world_constants::DEFAULT_SEED,
                .verify_survivor_resources = true
            },
            .expected =
            {
                .tag_world_size      = "World:",
                .tag_world_seed      = "Seed:",
                .tag_world_legend    = "Legend:",
                .tag_world_resources = "Resources:",
                .tag_world_survivors = "Survivors:",
                .tag_world_S         = "S",
                .tag_world_ID        = "ID:",
                .tag_world_health    = "Health:",
                .tag_world_satiety   = "Satiety:",
                .tag_survivor_inventory = "Inventory:",
                .tag_survivor_resources = "Available resources:",
            }
        }
    };
}

#endif /* __TERMINAL_RENDERER_RENDER_TESTS_HPP__ */
