#ifndef __RESOURCE_SYSTEM_TRY_DROP_TESTS_HPP__
#define __RESOURCE_SYSTEM_TRY_DROP_TESTS_HPP__

#include <array>
#include <cstdint>
#include <stdexcept>
#include <string_view>

#include "Cell.hpp"
#include "Resource.hpp"
#include "World.hpp"

namespace frontier::unit_test::resource_system::test_data
{
    using frontier::core::resource::Resource;
    using frontier::core::resource::quantity_t;
    using frontier::core::world::World;
    using frontier::core::world::WorldConfig;
    using frontier::core::world::seed_t;

    inline constexpr quantity_t CELL_MAX = frontier::core::cell::constants::MAX_QUANTITY_PER_RESOURCE;

    /* A 1x1 world whose only cell is walkable and empty, so tests control its content */
    inline World makeWalkableWorld(void)
    {
        for (seed_t seed = 0U; seed < 1000U; seed++)
        {
            World world{WorldConfig{.width = 1U, .height = 1U, .seed = seed}};

            if (world.canMoveTo({0U, 0U}))
            {
                for (std::size_t i = 0; i < frontier::core::resource::constants::RESOURCE_COUNT; i++)
                {
                    world.getCell(0U, 0U).takeResource(static_cast<Resource>(i), UINT32_MAX);
                }

                return world;
            }
        }

        throw std::runtime_error("No walkable 1x1 world found");
    }

    /* A 1x1 world whose only cell is water */
    inline World makeWaterWorld(void)
    {
        for (seed_t seed = 0U; seed < 1000U; seed++)
        {
            World world{WorldConfig{.width = 1U, .height = 1U, .seed = seed}};

            if (world.getCell(0U, 0U).getTerrain() == frontier::core::terrain::Terrain::WATER)
            {
                return world;
            }
        }

        throw std::runtime_error("No water 1x1 world found");
    }

    struct ResourceSystemTryDropInputs
    {
        quantity_t inventory_quantity;
        quantity_t cell_prefill;
        quantity_t requested;
    };

    struct ResourceSystemTryDropExpected
    {
        quantity_t dropped;
        quantity_t inventory_left;
        quantity_t cell_total;
    };

    struct ResourceSystemTryDropScenario
    {
        std::string_view                name;
        ResourceSystemTryDropInputs     inputs;
        ResourceSystemTryDropExpected   expected;
    };

    constexpr std::array resource_system_try_drop_scenarios
    {
        ResourceSystemTryDropScenario
        {
            .name     = "Drop_part_of_the_inventory",
            .inputs   = {10, 0, 4},
            .expected = {4, 6, 4}
        },

        ResourceSystemTryDropScenario
        {
            .name     = "Drop_the_whole_inventory",
            .inputs   = {10, 0, 10},
            .expected = {10, 0, 10}
        },

        ResourceSystemTryDropScenario
        {
            .name     = "Request_more_than_owned",
            .inputs   = {5, 0, 10},
            .expected = {5, 0, 5}
        },

        ResourceSystemTryDropScenario
        {
            .name     = "Request_nothing",
            .inputs   = {10, 0, 0},
            .expected = {0, 10, 0}
        },

        ResourceSystemTryDropScenario
        {
            .name     = "Empty_inventory",
            .inputs   = {0, 0, 10},
            .expected = {0, 0, 0}
        },

        ResourceSystemTryDropScenario
        {
            .name     = "Add_to_existing_cell_content",
            .inputs   = {10, 7, 10},
            .expected = {10, 0, 17}
        },

        ResourceSystemTryDropScenario
        {
            .name     = "Limited_by_cell_space",
            .inputs   = {10, CELL_MAX - 3, 10},
            .expected = {3, 7, CELL_MAX}
        },

        ResourceSystemTryDropScenario
        {
            .name     = "Full_cell",
            .inputs   = {10, CELL_MAX, 10},
            .expected = {0, 10, CELL_MAX}
        },

        ResourceSystemTryDropScenario
        {
            .name     = "Request_maximal_quantity",
            .inputs   = {10, 0, UINT32_MAX},
            .expected = {10, 0, 10}
        },
    };
}

#endif /* __RESOURCE_SYSTEM_TRY_DROP_TESTS_HPP__ */
