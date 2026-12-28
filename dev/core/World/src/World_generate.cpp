#include "World.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <random>
#include <span>
#include <vector>

namespace frontier::core::world
{
    using namespace std;

    namespace
    {
        namespace resource = frontier::core::resource;

        using resource::Resource;
        using resource::quantity_t;

        inline constexpr uint32_t PERCENT_RANGE               = 100U;
        inline constexpr uint32_t MOISTURE_SEED_SALT           = 0x9E3779B9U;
        inline constexpr size_t   FRACTAL_OCTAVE_COUNT         = 4U;
        inline constexpr uint32_t FRACTAL_OCTAVE_SEED_OFFSET   = 101U;
        inline constexpr size_t   NEIGHBOR_RADIUS              = 1U;
        inline constexpr size_t   SMOOTHING_MAJORITY           = 5U;
        inline constexpr size_t   NOISE_SCALE                  = 1U;
        inline constexpr double   AMPLITUDE_DECAY              = 0.5;
        inline constexpr double   FREQUENCY_GROWTH             = 2.0;
        inline constexpr double   ISLAND_COORDINATE_SCALE      = 2.0;
        inline constexpr double   ISLAND_CELL_OFFSET            = 0.5;
        inline constexpr double   ISLAND_DIAGONAL_SCALE        = 1.4142135623730951;
        inline constexpr double   QUANTILE_EMPTY_VALUE         = -1.0e9;
        inline constexpr float    SMOOTH_STEP_FIRST_SCALE      = 3.0F;
        inline constexpr float    SMOOTH_STEP_SECOND_SCALE     = 2.0F;
        inline constexpr float    UINT32_MAX_AS_FLOAT          = 4294967295.0F;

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

        size_t indexOf(const size_t x, const size_t y, const size_t width) noexcept
        {
            return y * width + x;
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
            return value * value * (SMOOTH_STEP_FIRST_SCALE - SMOOTH_STEP_SECOND_SCALE * value);
        }

        /* Converts a hashed lattice point into the range from zero to one.*/
        float latticeValue(const seed_t seed, const LatticePoint point) noexcept
        {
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

        double fractalNoise(
            const size_t x,
            const size_t y,
            const double scale,
            const seed_t seed) noexcept
        {
            double sum       = 0.0;
            double amplitude = 1.0;
            double total     = 0.0;
            double frequency = 1.0 / max(scale, 1.0);

            for (size_t octave = 0U; octave < FRACTAL_OCTAVE_COUNT; octave++)
            {
                sum += amplitude * static_cast<double>(valueNoise(
                                                        seed + static_cast<uint32_t>(octave) * FRACTAL_OCTAVE_SEED_OFFSET,
                                                        {
                                                            static_cast<float>(static_cast<double>(x) * frequency),
                                                            static_cast<float>(static_cast<double>(y) * frequency)
                                                        },
                                                        NOISE_SCALE));
                total     += amplitude;
                amplitude *= AMPLITUDE_DECAY;
                frequency *= FREQUENCY_GROWTH;
            }

            return sum / total;
        }


        double islandPenalty(
            const size_t x,
            const size_t y,
            const size_t width,
            const size_t height,
            const double strength) noexcept
        {
            double penalty;

            if (strength <= 0.0)
            {
                penalty = 0.0;
            }
            else
            {
                const double nx =
                    ISLAND_COORDINATE_SCALE
                    * (static_cast<double>(x) + ISLAND_CELL_OFFSET)
                    / static_cast<double>(width)
                    - 1.0;
                const double ny =
                    ISLAND_COORDINATE_SCALE
                    * (static_cast<double>(y) + ISLAND_CELL_OFFSET)
                    / static_cast<double>(height)
                    - 1.0;

                const double distance = sqrt(nx * nx + ny * ny) / ISLAND_DIAGONAL_SCALE;

                penalty = strength * distance * distance;
            }

            return penalty;
        }


        double quantile(vector<double> values, const double ratio) noexcept
        {
            double quantile;

            if ((values.empty()) || (ratio <= 0.0))
            {
                quantile = QUANTILE_EMPTY_VALUE;
            }
            else
            {
                const double clamped = min(ratio, 1.0);
                const size_t k       = static_cast<size_t>(clamped * static_cast<double>(values.size() - 1U));

                nth_element(values.begin(), values.begin() + static_cast<ptrdiff_t>(k), values.end());
                quantile = values[k];
            }

            return quantile;
        }


        void smoothTerrain(vector<cell::Cell> &cells, const size_t width, const size_t height) noexcept
        {
            vector<terrain::Terrain> source;
            source.reserve(cells.size());
            for (const cell::Cell &worldCell : cells)
            {
                source.push_back(worldCell.getTerrain());
            }

            for (size_t y = 0U; y < height; y++)
            {
                for (size_t x = 0U; x < width; x++)
                {
                    array<size_t, static_cast<size_t>(terrain::Terrain::COUNT)> counts{};
                    for (int dy = -static_cast<int>(NEIGHBOR_RADIUS);
                         dy <= static_cast<int>(NEIGHBOR_RADIUS);
                         dy++)
                    {
                        for (int dx = -static_cast<int>(NEIGHBOR_RADIUS);
                             dx <= static_cast<int>(NEIGHBOR_RADIUS);
                             dx++)
                        {
                            const int nx = static_cast<int>(x) + dx;
                            const int ny = static_cast<int>(y) + dy;
                            if ((dx != 0 || dy != 0)
                                && (nx >= 0) && (ny >= 0)
                                && static_cast<size_t>(nx) < width
                                && static_cast<size_t>(ny) < height)
                            {
                                const terrain::Terrain kind = source[indexOf(static_cast<size_t>(nx), static_cast<size_t>(ny), width)];
                                counts[static_cast<size_t>(kind)]++;
                            }
                        }
                    }

                    const size_t majority = static_cast<size_t>(distance(
                        counts.begin(),
                        max_element(counts.begin(), counts.end())));

                    if (counts[majority] >= SMOOTHING_MAJORITY)
                    {
                        cells[indexOf(x, y, width)] = cell::Cell(static_cast<terrain::Terrain>(majority));
                    }
                }
            }
        }
    }


    void World::_Generate(void) noexcept
    {
        mt19937                           rng(static_cast<mt19937::result_type>(_WorldConfig.seed));
        uniform_int_distribution<uint32_t> chance(0U, PERCENT_RANGE - 1U);

        vector<double> elevation(_WorldConfig.width * _WorldConfig.height);

        for (size_t y = 0U; y < _WorldConfig.height; y++)
        {
            for (size_t x = 0U; x < _WorldConfig.width; x++)
            {
                elevation[indexOf(x, y, _WorldConfig.width)] =
                    fractalNoise(x, y, _WorldConfig.elevationScale, _WorldConfig.seed)
                    - islandPenalty(
                        x,
                        y,
                        _WorldConfig.width,
                        _WorldConfig.height,
                        _WorldConfig.islandStrength);
            }
        }

        const double    waterLevel = quantile(elevation, _WorldConfig.waterRatio);
        vector<double>  moisture(_WorldConfig.width * _WorldConfig.height, 0.0);
        vector<double>  landMoisture;
        landMoisture.reserve(_WorldConfig.width * _WorldConfig.height);
        for (size_t y = 0U; y < _WorldConfig.height; y++)
        {
            for (size_t x = 0U; x < _WorldConfig.width; x++)
            {
                const size_t index = indexOf(x, y, _WorldConfig.width);
                if (elevation[index] > waterLevel)
                {
                    moisture[index] = fractalNoise(
                        x,
                        y,
                        _WorldConfig.moistureScale,
                        _WorldConfig.seed ^ MOISTURE_SEED_SALT);
                    landMoisture.push_back(moisture[index]);
                }
            }
        }


        const double forestLevel = quantile(landMoisture, 1.0 - _WorldConfig.forestRatio);
        for (size_t y = 0U; y < _WorldConfig.height; y++)
        {
            for (size_t x = 0U; x < _WorldConfig.width; x++)
            {
                const size_t index = indexOf(x, y, _WorldConfig.width);
                terrain::Terrain kind = terrain::Terrain::WATER;
                if (elevation[index] > waterLevel)
                {
                    kind = (_WorldConfig.forestRatio > 0.0) && (moisture[index] > forestLevel)
                         ? terrain::Terrain::FOREST
                         : terrain::Terrain::GRASS;
                }
                _Cells[index] = cell::Cell(kind);
            }
        }

        for (size_t pass = 0U; pass < _WorldConfig.smoothingPasses; pass++)
        {
            smoothTerrain(_Cells, _WorldConfig.width, _WorldConfig.height);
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
