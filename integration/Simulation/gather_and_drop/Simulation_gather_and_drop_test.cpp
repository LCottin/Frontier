#include <gtest/gtest.h>

#include <optional>

#include "Simulation.hpp"

namespace frontier::integration::simulation
{
    using frontier::core::simulation::Simulation;
    using frontier::core::resource::Resource;
    using frontier::core::resource::quantity_t;
    using frontier::core::world::seed_t;
    using frontier::core::world::WorldConfig;

    namespace resource_constants = frontier::core::resource::constants;

    struct Spot
    {
        seed_t   seed;
        Resource resource;
        quantity_t quantity;
    };

    /* Seed of a 1x1 world whose walkable cell holds some resource */
    static std::optional<Spot> findResourceSpot(void)
    {
        for (seed_t seed = 0U; seed < 1000U; seed++)
        {
            const Simulation simulation(
                WorldConfig{.width = 1U, .height = 1U, .seed = seed},
                1U);
            const auto      &cell = simulation.getWorld().getCell(0U, 0U);

            if (simulation.getWorld().canMoveTo({0U, 0U}))
            {
                for (std::size_t i = 0; i < resource_constants::RESOURCE_COUNT; i++)
                {
                    const Resource resource = static_cast<Resource>(i);

                    if (cell.getResourceQuantity(resource) > 0U)
                    {
                        return Spot{seed, resource, cell.getResourceQuantity(resource)};
                    }
                }
            }
        }

        return std::nullopt;
    }

    TEST(SimulationGatherAndDropTest, GatherMovesResourcesFromTheCellToTheSurvivor)
    {
        const auto spot = findResourceSpot();
        ASSERT_TRUE(spot.has_value());

        Simulation simulation(
            WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
            1U);
        const auto id = simulation.getSurvivors().front().getID();

        EXPECT_EQ(simulation.tryGatherResource(id, spot->resource, UINT32_MAX), spot->quantity);

        EXPECT_EQ(simulation.getWorld().getCell(0U, 0U).getResourceQuantity(spot->resource), 0U);
        EXPECT_EQ(simulation.getSurvivors().front().getInventory().count(spot->resource), spot->quantity);
    }

    TEST(SimulationGatherAndDropTest, DropGivesTheResourcesBackToTheCell)
    {
        const auto spot = findResourceSpot();
        ASSERT_TRUE(spot.has_value());

        Simulation simulation(
            WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
            1U);
        const auto id = simulation.getSurvivors().front().getID();

        ASSERT_EQ(simulation.tryGatherResource(id, spot->resource, UINT32_MAX), spot->quantity);

        EXPECT_EQ(simulation.tryDropResource(id, spot->resource, UINT32_MAX), spot->quantity);

        EXPECT_EQ(simulation.getWorld().getCell(0U, 0U).getResourceQuantity(spot->resource), spot->quantity);
        EXPECT_TRUE(simulation.getSurvivors().front().getInventory().isEmpty());
    }

    TEST(SimulationGatherAndDropTest, UnknownSurvivorMovesNothing)
    {
        const auto spot = findResourceSpot();
        ASSERT_TRUE(spot.has_value());

        Simulation simulation(
            WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
            1U);

        EXPECT_EQ(simulation.tryGatherResource(UINT32_MAX, spot->resource, 1U), 0U);
        EXPECT_EQ(simulation.tryDropResource(UINT32_MAX, spot->resource, 1U), 0U);

        EXPECT_EQ(simulation.getWorld().getCell(0U, 0U).getResourceQuantity(spot->resource), spot->quantity);
    }

    TEST(SimulationGatherAndDropTest, InventoryIsKeptWhenTimePasses)
    {
        const auto spot = findResourceSpot();
        ASSERT_TRUE(spot.has_value());

        Simulation simulation(
            WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
            1U);
        const auto id = simulation.getSurvivors().front().getID();

        ASSERT_EQ(simulation.tryGatherResource(id, spot->resource, UINT32_MAX), spot->quantity);

        for (int tick = 0; tick < 250; tick++)
        {
            simulation.update();
        }

        ASSERT_EQ(simulation.getSurvivors().size(), 1U);
        EXPECT_EQ(simulation.getSurvivors().front().getInventory().count(spot->resource), spot->quantity);
    }

    TEST(SimulationGatherAndDropTest, SameSeedGivesTheSameGathering)
    {
        const auto spot = findResourceSpot();
        ASSERT_TRUE(spot.has_value());

        Simulation first(
            WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
            1U);
        Simulation second(
            WorldConfig{.width = 1U, .height = 1U, .seed = spot->seed},
            1U);

        EXPECT_EQ(
            first.tryGatherResource(first.getSurvivors().front().getID(), spot->resource, 3U),
            second.tryGatherResource(second.getSurvivors().front().getID(), spot->resource, 3U));
    }
}
