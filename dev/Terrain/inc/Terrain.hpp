#ifndef __TERRAIN_HPP__
#define __TERRAIN_HPP__

#include <cstdint>

enum class Terrain : std::uint8_t
{
    GRASS,
    WATER,
    FOREST,

    MAX_TERRAIN_TYPES
};

#endif /* __TERRAIN_HPP__ */
