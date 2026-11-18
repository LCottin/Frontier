#ifndef __SIMULATION_UPDATE_NEEDS_HPP__
#define __SIMULATION_UPDATE_NEEDS_HPP__

#include <array>
#include <cstdint>
#include <string_view>

#include "Survivor.hpp"
#include "NeedsSystem.hpp"

namespace frontier::integration::simulation::test_data
{
    namespace survivor_constants = frontier::core::survivor::constants;
    namespace needs_constants    = frontier::core::needs_system::constants;

    struct SimulationUpdateNeedsInputs
    {
        std::uint32_t nb_survivors;
        std::uint32_t nb_ticks;
    };

    struct SimulationUpdateNeedsExpected
    {
        std::uint32_t satiety;
        std::uint32_t health;
    };

    struct SimulationUpdateNeedsScenario
    {
        std::string_view                name;
        SimulationUpdateNeedsInputs     inputs;
        SimulationUpdateNeedsExpected   expected;
    };

    constexpr std::array simulation_update_needs_scenarios
    {
        SimulationUpdateNeedsScenario
        {
            .name   = "Start_values",
            .inputs =
            {
                .nb_survivors = 0,
                .nb_ticks     = 0,
            },
            .expected =
            {
                .satiety = survivor_constants::INITIAL_SATIETY,
                .health  = survivor_constants::INITIAL_HEALTH
            }
        },

        SimulationUpdateNeedsScenario
        {
            .name   = "Intermediate_values",
            .inputs =
            {
                .nb_survivors = UINT8_MAX,
                .nb_ticks     = UINT8_MAX,
            },
            .expected =
            {
                .satiety = survivor_constants::INITIAL_SATIETY - (2 * needs_constants::NEED_DECAY_AMOUNT),
                .health  = survivor_constants::INITIAL_HEALTH
            }
        },

        SimulationUpdateNeedsScenario
        {
            .name   = "Maximal_values",
            .inputs =
            {
                .nb_survivors = UINT16_MAX,
                .nb_ticks     = 199 * needs_constants::NEED_DECAY_INTERVAL,
            },
            .expected =
            {
                .satiety = 0,
                .health  = 1
            }
        },
    };
}

#endif /* __SIMULATION_UPDATE_NEEDS_HPP__ */
