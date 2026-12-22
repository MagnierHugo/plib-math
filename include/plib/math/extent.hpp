#pragma once
#ifndef PLIB_MATH_EXTENT_HPP
#define PLIB_MATH_EXTENT_HPP

#include <plib/config.hpp>

#ifndef PLIB_MODULE
#include <array>
#include <concepts>
#include <cstddef>
#include <stdexcept>
#endif

PLIB_EXPORT namespace plib::math
{

template <class T>
concept is_extent = requires {
    typename T::size_type;
    { T::rank() } -> std::same_as<typename T::size_type>;
    { T::size() } -> std::same_as<typename T::size_type>;
    { T::extent() } -> std::same_as<std::array<typename T::size_type, T::rank()>>;
}; // concept is_extent

template <std::size_t... Sizes>
struct Extent {
    using size_type = std::size_t;

    PLIB_NO_DISCARD static consteval auto rank() noexcept -> size_type;
    PLIB_NO_DISCARD static consteval auto size() noexcept -> size_type;

    using geometry_type = std::array<size_type, rank()>;

    PLIB_NO_DISCARD static consteval auto extent() noexcept -> geometry_type;
    PLIB_NO_DISCARD static consteval auto strides() noexcept -> geometry_type;
    PLIB_NO_DISCARD static constexpr auto index_to_indices(size_type index) -> geometry_type;
    PLIB_NO_DISCARD static constexpr auto indices_to_index(const std::convertible_to<size_type> auto&... indices) -> size_type;
}; // struct Extent

} // namespace plib::math

#include "extent.tpp"

#endif // PLIB_MATH_EXTENT_HPP
