#ifndef __COMMAND_SYSTEM_TEST_UTILS_HPP__
#define __COMMAND_SYSTEM_TEST_UTILS_HPP__

#include <optional>

#include "Simulation.hpp"

namespace frontier::integration::command_system::test_utils
{
    using frontier::core::resource::Resource;
    using frontier::core::resource::quantity_t;
    using frontier::core::simulation::Simulation;
    using frontier::core::world::WorldConfig;
    using frontier::core::world::seed_t;

    struct ResourceSpot
    {
        seed_t      seed;
        Resource    resource;
        quantity_t  quantity;
    };

    inline std::optional<ResourceSpot> findResourceSpot(void)
    {
        for (seed_t seed = 0U; seed < 1000U; seed++)
        {
            const Simulation simulation(
                WorldConfig{.width = 1U, .height = 1U, .seed = seed},
                1U);

            if (simulation.getWorld().canMoveTo({0U, 0U}) == false)
            {
                continue;
            }

            const auto& cell = simulation.getWorld().getCell(0U, 0U);
            for (std::size_t i = 0U;
                 i < frontier::core::resource::constants::RESOURCE_COUNT;
                 i++)
            {
                const Resource resource = static_cast<Resource>(i);
                const quantity_t quantity = cell.getResourceQuantity(resource);

                if (quantity >= 2U)
                {
                    return ResourceSpot{seed, resource, quantity};
                }
            }
        }

        return std::nullopt;
    }
}

#endif /* __COMMAND_SYSTEM_TEST_UTILS_HPP__ */
