#ifndef __BINDING_HPP__
#define __BINDING_HPP__

#include <ranges>

#include <godot_cpp/variant/array.hpp>

#include "CommandBinding.hpp"
#include "GodotBinding.hpp"
#include "ResourceBinding.hpp"


namespace frontier::rendering::gui::binding
{
    template <std::ranges::input_range Range>
    godot::Array toArray(const Range &range)
    {
        godot::Array array;

        for (const auto &item : range)
        {
            array.push_back(toVariant(item));
        }

        return array;
    }
}

#endif /* __BINDING_HPP__ */
