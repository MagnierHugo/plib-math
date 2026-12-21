#pragma once
#ifndef PLIB_MATH_MATH_HPP
#define PLIB_MATH_MATH_HPP

#include <plib/config.hpp>

#ifndef PLIB_MODULE
    #include <cstddef>
    #include <plib/utils/align.hpp>
#endif

PLIB_EXPORT namespace plib::math
{

/// `x * x`.
template <class T>
PLIB_NO_DISCARD constexpr T square(T x) noexcept
{
    return x * x;
}

/// Number of elements after padding `count` up to a multiple of `lanes` (a power of two).
PLIB_NO_DISCARD constexpr std::size_t padded_count(std::size_t count, std::size_t lanes) noexcept
{
    return plib::utils::align_up(count, lanes);
}

} // namespace plib::math

#endif // PLIB_MATH_MATH_HPP
