#ifndef __WORLD_HPP__
#define __WORLD_HPP__

#include <cstdint>
#include <optional>
#include <vector>

#include "Cell.hpp"
#include "Terrain.hpp"
#include "Survivor.hpp"

namespace frontier::core::world
{
    namespace constants
    {
        inline constexpr std::size_t    MIN_WIDTH                   =    1U;
        inline constexpr std::size_t    MIN_HEIGHT                  =    1U;
        inline constexpr std::size_t    DEFAULT_WIDTH               =  800U;
        inline constexpr std::size_t    DEFAULT_HEIGHT              =  600U;
        inline constexpr std::uint32_t  DEFAULT_SEED                =    0U;
        inline constexpr std::size_t    MAX_WIDTH                   = 1920U;
        inline constexpr std::size_t    MAX_HEIGHT                  = 1080U;
        inline constexpr std::size_t    DEFAULT_SMOOTHING_PASSES    =    2U;
        inline constexpr double         DEFAULT_WATER_RATIO         =   0.20;
        inline constexpr double         DEFAULT_FOREST_RATIO        =   0.35;
        inline constexpr double         DEFAULT_ELEVATION_SCALE     =  24.0;
        inline constexpr double         DEFAULT_MOISTURE_SCALE      =  16.0;
        inline constexpr double         DEFAULT_ISLAND_STRENGTH     =   0.0;
    }

    namespace cell     = frontier::core::cell;
    namespace terrain  = frontier::core::terrain;
    namespace survivor = frontier::core::survivor;

    using seed_t = std::uint32_t;

    struct WorldConfig
    {
        std::size_t width           = constants::DEFAULT_WIDTH;
        std::size_t height          = constants::DEFAULT_HEIGHT;
        seed_t      seed            = constants::DEFAULT_SEED;
        double      waterRatio      = constants::DEFAULT_WATER_RATIO;
        double      forestRatio     = constants::DEFAULT_FOREST_RATIO;
        double      elevationScale  = constants::DEFAULT_ELEVATION_SCALE;
        double      moistureScale   = constants::DEFAULT_MOISTURE_SCALE;
        double      islandStrength  = constants::DEFAULT_ISLAND_STRENGTH;
        std::size_t smoothingPasses = constants::DEFAULT_SMOOTHING_PASSES;
    };

    class World
    {
        public:
            explicit World(const WorldConfig &config);

            std::size_t     getWidth(void)                                         const noexcept;
            std::size_t     getHeight(void)                                        const noexcept;
            seed_t          getSeed(void)                                          const noexcept;
            bool            canMoveTo(const survivor::position_t &position)        const noexcept;
            const cell::Cell &getCell(const survivor::position_t &position) const;
            const cell::Cell &getCell(
                                const std::size_t row,
                                const std::size_t line)             const;
            cell::Cell       &getCell(const survivor::position_t &position);
            cell::Cell       &getCell(
                                const std::size_t row,
                                const std::size_t line);
            std::optional<survivor::position_t> findSpawnCell(void)                const noexcept;

        private:
            WorldConfig             _WorldConfig;
            std::vector<cell::Cell> _Cells;

            void _Generate(void)                                               noexcept;
            bool _IsPositionInside(const survivor::position_t &position) const noexcept;
            bool _IsPositionInside(
                    const std::size_t row,
                    const std::size_t line)                   const noexcept;

            std::optional<survivor::position_t> _FindNearestCell(const terrain::Terrain kind) const noexcept;
            bool                                _IsCellWalkable(const terrain::Terrain cell)  const noexcept;
    };
}

#endif /* __WORLD_HPP__ */
