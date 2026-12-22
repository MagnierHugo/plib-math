#pragma once
#ifndef PLIB_MATH_EXTENT_TPP
#define PLIB_MATH_EXTENT_TPP

#ifndef PLIB_MATH_EXTENT_HPP
#error "This file should only be included by extent.hpp"
#include "extent.hpp"
#endif

namespace plib::math
{

template<std::size_t... Sizes>
PLIB_NO_DISCARD consteval auto Extent<Sizes...>::rank() noexcept -> size_type {
    return sizeof...(Sizes);
} // function Extent::rank

template<std::size_t... Sizes>
PLIB_NO_DISCARD consteval auto Extent<Sizes...>::size() noexcept -> size_type {
    return (Sizes * ...);
} // function Extent::size

template<std::size_t... Sizes>
PLIB_NO_DISCARD consteval auto Extent<Sizes...>::extent() noexcept -> geometry_type {
    return { Sizes... };
} // function Extent::extent

template<std::size_t... Sizes>
PLIB_NO_DISCARD consteval auto Extent<Sizes...>::strides() noexcept -> geometry_type {
    const auto extent_array = extent();
    const auto end_index = rank() - 1;
    geometry_type result;

    result[end_index] = 1;

    for (auto i{ end_index }; i-- > 0;) {
        result[i] = result[i + 1] * extent_array[i + 1];
    }

    return result;
} // function Extent::strides

template<std::size_t... Sizes>
PLIB_NO_DISCARD constexpr auto Extent<Sizes...>::index_to_indices(size_type index) -> geometry_type {
    constexpr auto strides_array = strides();
    constexpr auto total_size = size();

    if (index >= total_size) {
        throw std::out_of_range("Index is out of range for the given extent.");
    }

    std::array<size_type, rank()> indices{};

    for (size_type i = 0; i < rank(); ++i) {
        const auto stride = strides_array[i];
        indices[i] = index / stride;
        index %= stride;
    }

    return indices;
} // function Extent::index_to_indices

template<std::size_t... Sizes>
PLIB_NO_DISCARD constexpr auto Extent<Sizes...>::indices_to_index(const std::convertible_to<size_type> auto&... indices) -> size_type {
    static_assert(sizeof...(indices) == rank());

    if (((indices >= Sizes) || ...)) {
        throw std::out_of_range("Index is out of range for the given extent.");
    }

    const auto [...strides_] = strides();
    return { ((indices * strides_) + ...) };
} // function Extent::indices_to_index

} // namespace plib::math

#endif