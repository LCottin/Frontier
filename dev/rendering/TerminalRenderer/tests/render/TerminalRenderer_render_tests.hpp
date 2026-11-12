#ifndef __TERMINAL_RENDERER_RENDER_TESTS_HPP__
#define __TERMINAL_RENDERER_RENDER_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "World.hpp"

namespace frontier::unit_test::terminal_render::test_data
{
    using frontier::core::world::seed_t;

    struct TerminalRendererInputs
    {
        std::uint64_t world_width;
        std::uint64_t world_height;
        seed_t        world_seed;
    };

    struct TerminalRendererExpected
    {
        std::string_view tag_world_size;
        std::string_view tag_world_seed;
        std::string_view tag_world_legend;
        std::string_view tag_world_survivors;
        std::string_view tag_world_S;
        std::string_view tag_world_ID;
        std::string_view tag_world_health;
        std::string_view tag_world_satiety;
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
                .world_width  = 1,
                .world_height = 1,
                .world_seed   = 0
            },
            .expected =
            {
                .tag_world_size      = "World:",
                .tag_world_seed      = "Seed:",
                .tag_world_legend    = "Legend:",
                .tag_world_survivors = "Survivors:",
                .tag_world_S         = "S",
                .tag_world_ID        = "ID:",
                .tag_world_health    = "Health:",
                .tag_world_satiety   = "Satiety:",
            }
        },
        TerminalRendererScenario
        {
            .name   = "Intermediate_world",
            .inputs =
            {
                .world_width  = 600,
                .world_height = 800,
                .world_seed   = UINT32_MAX/2
            },
            .expected =
            {
                .tag_world_size      = "World:",
                .tag_world_seed      = "Seed:",
                .tag_world_legend    = "Legend:",
                .tag_world_survivors = "Survivors:",
                .tag_world_S         = "S",
                .tag_world_ID        = "ID:",
                .tag_world_health    = "Health:",
                .tag_world_satiety   = "Satiety:",
            }
        },
        TerminalRendererScenario
        {
            .name   = "Maximal_world",
            .inputs =
            {
                .world_width  = 1920,
                .world_height = 1080,
                .world_seed   = UINT32_MAX
            },
            .expected =
            {
                .tag_world_size      = "World:",
                .tag_world_seed      = "Seed:",
                .tag_world_legend    = "Legend:",
                .tag_world_survivors = "Survivors:",
                .tag_world_S         = "S",
                .tag_world_ID        = "ID:",
                .tag_world_health    = "Health:",
                .tag_world_satiety   = "Satiety:",
            }
        }
    };
}

#endif /* __TERMINAL_RENDERER_RENDER_TESTS_HPP__ */
