#ifndef __TERRAIN_HPP__
#define __TERRAIN_HPP__

#include <array>
#include <cstdint>
#include <string_view>

enum class Terrain : std::uint8_t
{
    GRASS,
    WATER,
    FOREST,

    MAX_TERRAIN_TYPES
};

struct TerrainInfo
{
    std::string_view name;
    char             symbol;
};

inline constexpr std::array<TerrainInfo, static_cast<std::size_t>(Terrain::MAX_TERRAIN_TYPES)> terrain_info =
{{
    {"Grass",  '.'},
    {"Forest", 'T'},
    {"Water",  '~'}
}};

constexpr const TerrainInfo& getTerrainInfo(Terrain terrain) noexcept
{
    return terrain_info[static_cast<std::size_t>(terrain)];
}


#endif /* __TERRAIN_HPP__ */
