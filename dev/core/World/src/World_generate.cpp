#include "World.hpp"

#include <array>
#include <cmath>
#include <cstdint>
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

        struct ResourceSpawnRule
        {
            Resource   resource;
            uint32_t   chancePercent;
            quantity_t minQuantity;
            quantity_t maxQuantity;
        };

        constexpr array<ResourceSpawnRule, static_cast<uint32_t>(Resource::COUNT)> grass_rules
        {{
            {Resource::FIBER,   50U, 2U, 10U},
            {Resource::STONE,   15U, 1U,  5U},
            {Resource::BERRIES, 10U, 1U,  5U},
            {Resource::WOOD,    0U,  0U,  0U}
        }};

        constexpr array<ResourceSpawnRule, static_cast<uint32_t>(Resource::COUNT)> forest_rules
        {{
            {Resource::WOOD,    80U, 5U, 20U},
            {Resource::BERRIES, 30U, 1U, 10U},
            {Resource::FIBER,   0U,  0U,  0U},
            {Resource::STONE,   0U,  0U,  0U}
        }};

        span<const ResourceSpawnRule> getSpawnRules(const terrain::Terrain kind) noexcept
        {
            switch (kind)
            {
                case terrain::Terrain::GRASS:
                    return grass_rules;
                case terrain::Terrain::FOREST:
                    return forest_rules;
                case terrain::Terrain::WATER:
                case terrain::Terrain::COUNT:
                default:
                    return {};
            }
        }

        uint32_t hashLattice(const int32_t x, const int32_t y, const seed_t seed) noexcept
        {
            uint32_t value = seed;
            value ^= static_cast<uint32_t>(x) * 0x8DA6B343U;
            value ^= static_cast<uint32_t>(y) * 0xD8163841U;
            value ^= value >> 16U;
            value *= 0x7FEB352DU;
            value ^= value >> 15U;
            value *= 0x846CA68BU;
            value ^= value >> 16U;
            return value;
        }

        /*  Linearly interpolates between two values */
        float lerp(const float a, const float b, const float t) noexcept
        {
            return a + ((b - a) * t);
        }

        /* Smooths interpolation so transitions do not have hard linear corners */
        float smoothStep(const float value) noexcept
        {
            return value * value * (3.0F - 2.0F * value);
        }

        /* Converts a hashed lattice point into the range from zero to one.*/
        float latticeValue(const int32_t x, const int32_t y, const seed_t seed) noexcept
        {
            constexpr float UINT32_MAX_AS_FLOAT = 4294967295.0F;
            return static_cast<float>(hashLattice(x, y, seed)) / UINT32_MAX_AS_FLOAT;
        }

        /* Creates smooth value noise by interpolating four nearby lattice points. */
        float valueNoise(const float x, const float y, const int32_t scale, const seed_t seed) noexcept
        {
            const float   gridX = x / static_cast<float>(scale);
            const float   gridY = y / static_cast<float>(scale);
            const int32_t x0    = static_cast<int32_t>(floor(gridX));
            const int32_t y0    = static_cast<int32_t>(floor(gridY));
            const float   tx    = smoothStep(gridX - static_cast<float>(x0));
            const float   ty    = smoothStep(gridY - static_cast<float>(y0));

            const float top = lerp(
                latticeValue(x0, y0, seed),
                latticeValue(x0 + 1, y0, seed),
                tx);
            const float bottom = lerp(
                latticeValue(x0, y0 + 1, seed),
                latticeValue(x0 + 1, y0 + 1, seed),
                tx);

            return lerp(top, bottom, ty);
        }
    }

    void World::_Generate(void) noexcept
    {
        mt19937 rng(_Seed);
        uniform_int_distribution<uint32_t> chance(0U, PERCENT_RANGE - 1U);

        const int32_t broadScale  = static_cast<int32_t>(max(_Width, _Height) / 7U);
        const int32_t detailScale = max(3, broadScale / 3);

        for (size_t y = 0; y < _Height; y++)
        {
            for (size_t x = 0; x < _Width; x++)
            {
                const float worldX = static_cast<float>(x);
                const float worldY = static_cast<float>(y);

                const float landField =
                    (valueNoise(worldX, worldY, max(4, broadScale),  _Seed) * 0.75F) +
                    (valueNoise(worldX, worldY, max(3, detailScale), _Seed ^ 0xA511E9B3U) * 0.25F);

                const float forestField =
                    (valueNoise(worldX, worldY, max(3, detailScale), _Seed ^ 0x63D83595U) * 0.7F) +
                    (valueNoise(worldX, worldY, 3,                   _Seed ^ 0xB5297A4DU) * 0.3F);

                terrain::Terrain kind = terrain::Terrain::GRASS;
                if (landField < 0.34F)
                {
                    kind = terrain::Terrain::WATER;
                }
                else if (forestField > 0.56F)
                {
                    kind = terrain::Terrain::FOREST;
                }

                _Cells[y * _Width + x] = cell::Cell(kind);
            }
        }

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
