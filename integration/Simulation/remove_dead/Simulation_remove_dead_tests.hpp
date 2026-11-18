#ifndef __SIMULATION_REMOVE_DEAD_HPP__
#define __SIMULATION_REMOVE_DEAD_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "NeedsSystem.hpp"

namespace frontier::integration::simulation::test_data
{
    namespace needs_constants = frontier::core::needs_system::constants;

    struct SimulationRemoveDeadInputs
    {
        std::uint32_t nb_survivors;
        std::uint32_t nb_ticks;
    };

    struct SimulationRemoveDeadScenario
    {
        std::string_view               name;
        SimulationRemoveDeadInputs     inputs;
    };

    constexpr std::array simulation_remove_dead_scenarios
    {
        SimulationRemoveDeadScenario
        {
            .name   = "Minimal_survivor",
            .inputs =
            {
                .nb_survivors = 1,
                .nb_ticks     = 200 * needs_constants::NEED_DECAY_INTERVAL,
            },
        },

        SimulationRemoveDeadScenario
        {
            .name   = "Intermediate_survivors",
            .inputs =
            {
                .nb_survivors = UINT16_MAX,
                .nb_ticks     = 200 * needs_constants::NEED_DECAY_INTERVAL,
            },
        },

        SimulationRemoveDeadScenario
        {
            .name   = "Maximal_survivors",
            .inputs =
            {
                .nb_survivors = UINT32_MAX,
                .nb_ticks     = 200 * needs_constants::NEED_DECAY_INTERVAL,
            },
        },
    };
}

#endif /* __SIMULATION_REMOVE_DEAD_HPP__ */
