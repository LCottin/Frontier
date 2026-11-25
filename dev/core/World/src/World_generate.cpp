#include "World.hpp"

#include <array>
#include <random>
#include <span>

namespace frontier::core::world
{
    using namespace std;

    namespace
    {
        using frontier::core::resource::Resource;
        using frontier::core::resource::quantity_t;

        inline constexpr uint32_t PERCENT_RANGE = 100U;

        /* A resource appears in a cell with chancePercent %, in a random quantity [min, max] */
        struct ResourceSpawnRule
        {
            Resource   resource;
            uint32_t   chancePercent;
            quantity_t minQuantity;
            quantity_t maxQuantity;
        };

        constexpr array grass_rules
        {
            ResourceSpawnRule{Resource::FIBER,   50U, 2U, 10U},
            ResourceSpawnRule{Resource::STONE,   15U, 1U,  5U},
            ResourceSpawnRule{Resource::BERRIES, 10U, 1U,  5U},
        };

        constexpr array forest_rules
        {
            ResourceSpawnRule{Resource::WOOD,    80U, 5U, 20U},
            ResourceSpawnRule{Resource::BERRIES, 30U, 1U, 10U},
        };

        span<const ResourceSpawnRule> getSpawnRules(const terrain::Terrain kind) noexcept
        {
            span<const ResourceSpawnRule> rules;

            switch (kind)
            {
                case terrain::Terrain::GRASS:  rules = grass_rules;  break;
                case terrain::Terrain::FOREST: rules = forest_rules; break;
                case terrain::Terrain::WATER:
                case terrain::Terrain::COUNT:  break;
            }

            return rules;
        }
    }

    void World::_Generate(void) noexcept
    {
        mt19937 rng(_Seed);
        uniform_int_distribution<uint32_t> dist(0, UINT8_MAX);

        /* Terrain pass: it consumes the random numbers first, so the terrain of a seed
           does not depend on the resources generated afterwards. */
        for (size_t y = 0; y < _Height; y++)
        {
            for (size_t x = 0; x < _Width; x++)
            {
                const uint32_t value = dist(rng);
                _Cells[y * _Width + x] = cell::Cell(
                    static_cast<terrain::Terrain>(value % static_cast<uint32_t>(terrain::Terrain::COUNT)));
            }
        }

        /* Resource pass */
        uniform_int_distribution<uint32_t> chance(0U, PERCENT_RANGE - 1U);

        for (cell::Cell &worldCell : _Cells)
        {
            for (const ResourceSpawnRule &rule : getSpawnRules(worldCell.getTerrain()))
            {
                if (chance(rng) < rule.chancePercent)
                {
                    uniform_int_distribution<quantity_t> quantity(rule.minQuantity, rule.maxQuantity);

                    worldCell.addResource(rule.resource, quantity(rng));
                }
            }
        }
    }
}
