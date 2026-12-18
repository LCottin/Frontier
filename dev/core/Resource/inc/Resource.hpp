#ifndef __RESOURCE_HPP__
#define __RESOURCE_HPP__

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace frontier::core::resource
{
    using quantity_t = std::uint32_t;

    enum class Resource : std::uint8_t
    {
        WOOD,
        STONE,
        FIBER,
        BERRIES,

        COUNT
    };

    namespace constants
    {
        inline constexpr std::size_t RESOURCE_COUNT = static_cast<std::size_t>(Resource::COUNT);
    }

    /* Static definition of a resource kind (one entry per Resource value) */
    struct ResourceInfo
    {
        std::string_view name;
        char             symbol;
        quantity_t       maxStack;
    };

    /* A quantity of one kind of resource (inventory slot content) */
    struct ResourceStack
    {
        Resource   resource;
        quantity_t quantity;
    };

    using ResourceStacks = std::vector<ResourceStack>;

    inline constexpr std::array<ResourceInfo, constants::RESOURCE_COUNT> resource_info =
    {{
        {"Wood",    'w', 20U},
        {"Stone",   's', 20U},
        {"Fiber",   'f', 50U},
        {"Berries", 'b', 30U},
    }};

    constexpr bool isValidResource(Resource resource) noexcept
    {
        return static_cast<std::size_t>(resource) < constants::RESOURCE_COUNT;
    }

    constexpr std::size_t toIndex(Resource resource) noexcept
    {
        return static_cast<std::size_t>(resource);
    }

    constexpr const ResourceInfo& getResourceInfo(Resource resource) noexcept
    {
        return resource_info[toIndex(resource)];
    }
}

#endif /* __RESOURCE_HPP__ */
