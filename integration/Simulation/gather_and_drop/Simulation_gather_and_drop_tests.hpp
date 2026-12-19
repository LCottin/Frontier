#ifndef __SIMULATION_GATHER_AND_DROP_TESTS_HPP__
#define __SIMULATION_GATHER_AND_DROP_TESTS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Resource.hpp"

namespace frontier::integration::simulation::test_data
{
    using frontier::core::resource::quantity_t;

    enum class Action : std::uint8_t
    {
        GATHER_RESOURCES,
        GATHER_AND_DROP_RESOURCES,
        REJECT_UNKNOWN_SURVIVOR,
        KEEP_INVENTORY_WHILE_TIME_PASSES,
        SAME_SEED_GIVES_SAME_GATHERING
    };

    struct SimulationGatherAndDropScenario
    {
        std::string_view name;
        Action          action;
        quantity_t      requested_quantity;
        std::uint32_t   update_ticks;
    };

    constexpr std::array simulation_gather_and_drop_scenarios
    {
        SimulationGatherAndDropScenario
        {
            .name               = "Gather_moves_resources_from_cell_to_survivor",
            .action             = Action::GATHER_RESOURCES,
            .requested_quantity = UINT32_MAX,
            .update_ticks       = 0U
        },
        SimulationGatherAndDropScenario
        {
            .name               = "Drop_returns_resources_to_cell",
            .action             = Action::GATHER_AND_DROP_RESOURCES,
            .requested_quantity = UINT32_MAX,
            .update_ticks       = 0U
        },
        SimulationGatherAndDropScenario
        {
            .name               = "Unknown_survivor_moves_nothing",
            .action             = Action::REJECT_UNKNOWN_SURVIVOR,
            .requested_quantity = 1U,
            .update_ticks       = 0U
        },
        SimulationGatherAndDropScenario
        {
            .name               = "Inventory_is_kept_when_time_passes",
            .action             = Action::KEEP_INVENTORY_WHILE_TIME_PASSES,
            .requested_quantity = UINT32_MAX,
            .update_ticks       = 250U
        },
        SimulationGatherAndDropScenario
        {
            .name               = "Same_seed_gives_same_gathering",
            .action             = Action::SAME_SEED_GIVES_SAME_GATHERING,
            .requested_quantity = 3U,
            .update_ticks       = 0U
        }
    };
}

#endif /* __SIMULATION_GATHER_AND_DROP_TESTS_HPP__ */
