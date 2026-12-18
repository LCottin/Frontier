#ifndef __RESOURCE_SYSTEM_TRY_GATHER_TESTS_HPP__
#define __RESOURCE_SYSTEM_TRY_GATHER_TESTS_HPP__

#include <array>
#include <cstdint>
#include <stdexcept>
#include <string_view>

#include "Inventory.hpp"
#include "Resource.hpp"
#include "World.hpp"

namespace frontier::unit_test::resource_system::test_data
{
    using frontier::core::resource::Resource;
    using frontier::core::resource::quantity_t;
    using frontier::core::world::World;
    using frontier::core::world::WorldConfig;
    using frontier::core::world::seed_t;

    inline constexpr quantity_t CAPACITY =
        static_cast<quantity_t>(frontier::core::inventory::constants::SLOT_COUNT)
        * frontier::core::resource::getResourceInfo(Resource::WOOD).maxStack;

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

    struct ResourceSystemTryGatherInputs
    {
        quantity_t cell_quantity;
        quantity_t inventory_prefill;
        quantity_t requested;
    };

    struct ResourceSystemTryGatherExpected
    {
        quantity_t gathered;
        quantity_t cell_left;
        quantity_t inventory_total;
    };

    struct ResourceSystemTryGatherScenario
    {
        std::string_view                  name;
        ResourceSystemTryGatherInputs     inputs;
        ResourceSystemTryGatherExpected   expected;
    };

    constexpr std::array resource_system_try_gather_scenarios
    {
        ResourceSystemTryGatherScenario
        {
            .name     = "Gather_part_of_the_cell",
            .inputs   = {10, 0, 4},
            .expected = {4, 6, 4}
        },

        ResourceSystemTryGatherScenario
        {
            .name     = "Gather_the_whole_cell",
            .inputs   = {10, 0, 10},
            .expected = {10, 0, 10}
        },

        ResourceSystemTryGatherScenario
        {
            .name     = "Request_more_than_available",
            .inputs   = {5, 0, 10},
            .expected = {5, 0, 5}
        },

        ResourceSystemTryGatherScenario
        {
            .name     = "Request_nothing",
            .inputs   = {10, 0, 0},
            .expected = {0, 10, 0}
        },

        ResourceSystemTryGatherScenario
        {
            .name     = "Empty_cell",
            .inputs   = {0, 0, 10},
            .expected = {0, 0, 0}
        },

        ResourceSystemTryGatherScenario
        {
            .name     = "Add_to_existing_inventory_content",
            .inputs   = {10, 7, 10},
            .expected = {10, 0, 17}
        },

        ResourceSystemTryGatherScenario
        {
            .name     = "Limited_by_inventory_space",
            .inputs   = {10, CAPACITY - 3, 10},
            .expected = {3, 7, CAPACITY}
        },

        ResourceSystemTryGatherScenario
        {
            .name     = "Full_inventory",
            .inputs   = {10, CAPACITY, 10},
            .expected = {0, 10, CAPACITY}
        },

        ResourceSystemTryGatherScenario
        {
            .name     = "Request_maximal_quantity",
            .inputs   = {10, 0, UINT32_MAX},
            .expected = {10, 0, 10}
        },
    };
}

#endif /* __RESOURCE_SYSTEM_TRY_GATHER_TESTS_HPP__ */
