#include "World.hpp"

#include <algorithm>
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
        namespace resource = frontier::core::resource;

        using resource::Resource;
        using resource::quantity_t;

        inline constexpr uint32_t PERCENT_RANGE = 100U;

        struct ResourceSpawnRule
        {
            Resource        resource;
            uint32_t        chancePercent;
            quantity_t      minQuantity;
            quantity_t      maxQuantity;
        };

        struct NoisePoint
        {
            float x;
            float y;
        };

        struct LatticePoint
        {
            int32_t x;
            int32_t y;
        };

        struct FloatRange
        {
            float start;
            float end;
        };

        constexpr array<ResourceSpawnRule, resource::constants::RESOURCE_COUNT> grass_rules
        {{
            {Resource::FIBER,   50U, 2U, 10U},
            {Resource::STONE,   15U, 1U,  5U},
            {Resource::BERRIES, 10U, 1U,  5U},
            {Resource::WOOD,    0U,  0U,  0U}
        }};

        constexpr array<ResourceSpawnRule, resource::constants::RESOURCE_COUNT> forest_rules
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

        uint32_t hashLattice(const seed_t seed, const LatticePoint point) noexcept
        {
            uint32_t value = seed;
            value ^= static_cast<uint32_t>(point.x) * 0x8DA6B343U;
            value ^= static_cast<uint32_t>(point.y) * 0xD8163841U;
            value ^= value >> 16U;
            value *= 0x7FEB352DU;
            value ^= value >> 15U;
            value *= 0x846CA68BU;
            value ^= value >> 16U;
            return value;
        }

        /*  Linearly interpolates between two values */
        float lerp(const FloatRange values, const float amount) noexcept
        {
            return values.start + ((values.end - values.start) * amount);
        }

        /* Smooths interpolation so transitions do not have hard linear corners */
        float smoothStep(const float value) noexcept
        {
            return value * value * (3.0F - 2.0F * value);
        }

        /* Converts a hashed lattice point into the range from zero to one.*/
        float latticeValue(const seed_t seed, const LatticePoint point) noexcept
        {
            constexpr float UINT32_MAX_AS_FLOAT = 4294967295.0F;
            return static_cast<float>(hashLattice(seed, point)) / UINT32_MAX_AS_FLOAT;
        }

        /* Creates smooth value noise by interpolating four nearby lattice points. */
        float valueNoise(
            const seed_t     seed,
            const NoisePoint point,
            const size_t     scale) noexcept
        {
            const float      scaleAsFloat = static_cast<float>(scale);
            const NoisePoint gridPoint
            {
                point.x / scaleAsFloat,
                point.y / scaleAsFloat
            };

            const LatticePoint lower
            {
                static_cast<int32_t>(floor(gridPoint.x)),
                static_cast<int32_t>(floor(gridPoint.y))
            };

            const LatticePoint upper
            {
                lower.x + 1,
                lower.y + 1
            };

            const float amountX = smoothStep(gridPoint.x - static_cast<float>(lower.x));
            const float amountY = smoothStep(gridPoint.y - static_cast<float>(lower.y));

            const float top = lerp(
                {
                    latticeValue(seed, {lower.x, lower.y}),
                    latticeValue(seed, {upper.x, lower.y})
                },
                amountX);
            const float bottom = lerp(
                {
                    latticeValue(seed, {lower.x, upper.y}),
                    latticeValue(seed, {upper.x, upper.y})
                },
                amountX);

            return lerp({top, bottom}, amountY);
        }
    }

    void World::_Generate(void) noexcept
    {
        mt19937 rng(static_cast<mt19937::result_type>(_WorldConfig.seed));
        uniform_int_distribution<uint32_t> chance(0U, PERCENT_RANGE - 1U);

        const size_t broadScale  = max(static_cast<size_t>(4U), max(_WorldConfig.width, _WorldConfig.height) / 7U);
        const size_t detailScale = max(static_cast<size_t>(3U), broadScale / 3U);

        for (size_t y = 0; y < _WorldConfig.height; y++)
        {
            for (size_t x = 0; x < _WorldConfig.width; x++)
            {
                const NoisePoint point
                {
                    static_cast<float>(x),
                    static_cast<float>(y)
                };

                const float landField =
                    (valueNoise(_WorldConfig.seed, point, broadScale) * 0.75F) +
                    (valueNoise(_WorldConfig.seed, point, detailScale) * 0.25F);

                const float forestField =
                    (valueNoise(_WorldConfig.seed, point, detailScale) * 0.7F) +
                    (valueNoise(_WorldConfig.seed, point, 3U) * 0.3F);

                terrain::Terrain kind = terrain::Terrain::GRASS;
                if (landField < 0.34F)
                {
                    kind = terrain::Terrain::WATER;
                }
                else if (forestField > 0.56F)
                {
                    kind = terrain::Terrain::FOREST;
                }

                _Cells[y * _WorldConfig.width + x] = cell::Cell(kind);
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
