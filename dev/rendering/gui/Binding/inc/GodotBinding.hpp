#ifndef __GODOT_BINDING_HPP__
#define __GODOT_BINDING_HPP__

#include <cstdint>
#include <string>
#include <string_view>

#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/variant.hpp>


namespace frontier::rendering::gui::binding
{
    inline godot::String toGodotString(const std::string_view text)
    {
        const std::string copy(text);

        return godot::String::utf8(copy.c_str(), static_cast<std::int64_t>(copy.size()));
    }

    inline void setEntry(
        godot::Dictionary    &dictionary,
        const char           *key,
        const godot::Variant &value)
    {
        dictionary[godot::String(key)] = value;
    }

    template <typename T>
    constexpr std::int64_t toGodotInt(const T value) noexcept
    {
        return static_cast<std::int64_t>(value);
    }
}

#endif /* __GODOT_BINDING_HPP__ */
