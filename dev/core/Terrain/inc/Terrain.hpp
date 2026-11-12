#ifndef __TERRAIN_HPP__
#define __TERRAIN_HPP__

#include <array>
#include <cstdint>
#include <string_view>

namespace frontier::core::terrain
{
    enum class Terrain : std::uint8_t
    {
        GRASS,
        WATER,
        FOREST,

        COUNT
    };

    struct TerrainInfo
    {
        std::string_view name;
        char             symbol;
    };

    inline constexpr std::array<TerrainInfo, static_cast<std::size_t>(Terrain::COUNT)> terrain_info =
    {{
        {"Grass",  '.'},
        {"Water",  '~'},
        {"Forest", 'T'},
    }};

    constexpr const TerrainInfo& getTerrainInfo(Terrain terrain) noexcept
    {
        return terrain_info[static_cast<std::size_t>(terrain)];
    }
}

#endif /* __TERRAIN_HPP__ */
