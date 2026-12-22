#pragma once
#ifndef PLIB_MATH_EQUATION_STRING_TPP
#define PLIB_MATH_EQUATION_STRING_TPP

#ifndef PLIB_MATH_EQUATION_STRING_HPP
#error "This file should only be included by extent.hpp"
#include "equation_string.hpp"
#endif

namespace plib::math
{

consteval auto find_character(std::string_view value, char character) noexcept -> std::size_t {
    for (std::size_t i = 0; i < value.size(); ++i) {
        if (value[i] == character) {
            return i;
        }
    }
    return std::string_view::npos;
} // function find_character

consteval auto parse_equation(std::string_view equation) -> Equation {
    if (equation.empty()) {
        throw "EquationString ill-formed: empty string";
    }
    for (const char character : equation) {
        if (character == ' ') {
            throw "EquationString ill-formed: whitespaces disallowed";
        }
    }

    std::size_t delimiter = std::string_view::npos;
    for (std::size_t i = 0; i + 1 < equation.size(); ++i) {
        if (equation[i] == '-' && equation[i + 1] == '>') {
            delimiter = i;
            break;
        }
    }
    if (delimiter == std::string_view::npos) {
        throw "EquationString ill-formed: missing ->";
    }
    if (delimiter == 0) {
        throw "EquationString ill-formed: missing input";
    }
    if (delimiter + 2 >= equation.size()) {
        throw "EquationString ill-formed: missing output";
    }

    const auto input = equation.substr(0, delimiter);
    const auto output = equation.substr(delimiter + 2);
    const auto split = find_character(input, ',');

    if (split == std::string_view::npos) {
        throw "EquationString ill-formed: missing comma";
    }
    if (split == 0) {
        throw "EquationString ill-formed: missing lhs";
    }
    if (split + 1 >= input.size()) {
        throw "EquationString ill-formed: missing rhs";
    }

    const auto lhs = input.substr(0, split);
    const auto rhs = input.substr(split + 1);
    if (lhs.size() != rhs.size()) {
        throw "EquationString ill-formed: lhs and rhs must have the same size";
    }

    const auto total = lhs.size() + rhs.size();
    if (output.size() > total) {
        throw "EquationString ill-formed: output too long";
    }
    if ((total - output.size()) % 2 != 0) {
        throw "EquationString ill-formed: inconsistent dimensions";
    }

    for (const auto dimension : output) {
        const auto lhs_position = find_character(lhs, dimension);
        const auto rhs_position = find_character(rhs, dimension);
        if (lhs_position == std::string_view::npos && rhs_position == std::string_view::npos) {
            throw "EquationString ill-formed: output dimension is absent";
        }
        if (lhs_position != std::string_view::npos && rhs_position != std::string_view::npos) {
            throw "EquationString ill-formed: output dimension exists in both inputs";
        }
    }

    return {lhs, rhs, output};
} // function parse_equation

template<::plib::utils::FixedString S>
PLIB_NO_DISCARD consteval auto EquationString<S>::compression() -> compression_type {
    compression_type result{};
    auto lhs_indices = []<std::size_t... I>(std::index_sequence<I...>) consteval {
        return std::array<std::size_t, lhs_rank>{I...};
    }(std::make_index_sequence<lhs_rank>{});

    for (std::size_t i = 0; i < output_rank; ++i) {
        const auto lhs_position = find_character(lhs, output[i]);
        if (lhs_position != std::string_view::npos) {
            lhs_indices[lhs_position] = std::numeric_limits<std::size_t>::max();
        }
    }

    std::size_t compression_index = 0;
    for (std::size_t lhs_position = 0; lhs_position < lhs_indices.size(); ++lhs_position) {
        if (lhs_indices[lhs_position] == std::numeric_limits<std::size_t>::max()) {
            continue;
        }
        const auto rhs_position = find_character(rhs, lhs[lhs_position]);
        result[compression_index++] = {lhs_position, rhs_position};
    }
    return result;
} // function EquationString::compression

template<::plib::utils::FixedString S>
PLIB_NO_DISCARD consteval auto EquationString<S>::dimension_map() -> dimension_map_type {
    dimension_map_type result{};
    std::size_t index = 0;

    for (const auto dimension : output) {
        const auto lhs_position = find_character(lhs, dimension);
        if (lhs_position != std::string_view::npos) {
            result[index++] = lhs_position;
        } else {
            result[index++] = lhs_rank + find_character(rhs, dimension);
        }
    }
    return result;
} // function EquationString::dimension_map

template <::plib::utils::FixedString S>
constexpr auto operator""_eq() -> EquationString<S> {
    return {};
} // function operator""_eq

} // namespace plib::math

#endif