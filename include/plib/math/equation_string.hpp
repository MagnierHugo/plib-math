#pragma once
#ifndef PLIB_MATH_EQUATION_STRING_HPP
#define PLIB_MATH_EQUATION_STRING_HPP

#include <plib/config.hpp>

#ifndef PLIB_MODULE
#include <array>
#include <cstddef>
#include <limits>
#include <plib/utils/fixed_string.hpp>
#include <string_view>
#include <utility>
#endif

namespace plib::math
{

struct Equation {
    std::string_view lhs;
    std::string_view rhs;
    std::string_view output;
}; // struct Equation

consteval auto find_character(std::string_view value, char character) noexcept -> std::size_t;
consteval auto parse_equation(std::string_view equation) -> Equation;

} // namespace plib::math

PLIB_EXPORT namespace plib::math
{

template <::plib::utils::FixedString S>
struct EquationString {
    static constexpr Equation eq = parse_equation(S.view());
    static constexpr std::string_view lhs = eq.lhs;
    static constexpr std::string_view rhs = eq.rhs;
    static constexpr std::string_view output = eq.output;

    static constexpr std::size_t lhs_rank = lhs.size();
    static constexpr std::size_t rhs_rank = rhs.size();
    static constexpr std::size_t output_rank = output.size();
    static constexpr std::size_t compressed_rank = (lhs_rank + rhs_rank - output_rank) / 2;

    using compression_type = std::array<std::array<std::size_t, 2>, compressed_rank>;
    using dimension_map_type = std::array<std::size_t, output_rank>;

    PLIB_NO_DISCARD static consteval auto compression() -> compression_type;
    PLIB_NO_DISCARD static consteval auto dimension_map() -> dimension_map_type;
}; // struct EquationString

template <::plib::utils::FixedString S>
constexpr auto operator""_eq() -> EquationString<S>;

} // namespace plib::math

#include "equation_string.tpp"

#endif // PLIB_MATH_EQUATION_STRING_HPP
