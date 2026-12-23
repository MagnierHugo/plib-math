#pragma once
#ifndef PLIB_MATH_TENSOR_CORE_HPP
#define PLIB_MATH_TENSOR_CORE_HPP

#include <plib/config.hpp>

#ifndef PLIB_MODULE
#include <array>
#include <type_traits>
#include <string_view>

#include "extent.hpp"
#include "equation_string.hpp"
#include "plib/utils/fixed_string.hpp"

#endif


PLIB_EXPORT namespace plib::math
{

template<class Ty>
concept is_tensor = requires {
    typename Ty::value_type;
    typename Ty::extent_type;
    typename Ty::data_type;
} && requires(Ty val) {
    requires std::same_as<
        std::remove_cvref_t<decltype(val.data)>,
        typename Ty::data_type
    >;
} && is_extent<typename Ty::extent_type>;

template<class Lhs, class Rhs>
concept same_extent_tensors = is_tensor<Lhs> && is_tensor<Rhs>
    && (Lhs::extent_type::extent() == Rhs::extent_type::extent());

template<class Lhs, class Rhs>
concept are_addable_tensors = same_extent_tensors<Lhs, Rhs>;

// template<class Lhs, class Rhs>
// concept are_multipliable_tensors =


template<class Ty, class Extent>
requires(is_extent<Extent> && std::is_arithmetic_v<Ty>)
struct Tensor {
    // -- Type Aliases --
    using type = Tensor<Ty, Extent>;
    using value_type = Ty;
    using extent_type = Extent;
    using data_type = std::array<value_type, extent_type::size()>;

    // -- Data --
    data_type data;

    // -- Unary arithmetic operators --
    constexpr auto operator=(const type& rhs) noexcept -> type& = default;

    template<class Rhs>
    requires(same_extent_tensors<type, Rhs>)
    constexpr auto operator=(const Rhs& rhs) noexcept -> type&;

    template<class Rhs>
    requires(std::is_arithmetic_v<Rhs>)
    constexpr auto operator+=(const Rhs& rhs) noexcept -> type&;
    template<class Rhs>
    requires(same_extent_tensors<type, Rhs>)
    constexpr auto operator+=(const Rhs& rhs) noexcept -> type&;

    template<class Rhs>
    requires(std::is_arithmetic_v<Rhs>)
    constexpr auto operator-=(const Rhs& rhs) noexcept -> type&;
    template<class Rhs>
    requires(same_extent_tensors<type, Rhs>)
    constexpr auto operator-=(const Rhs& rhs) noexcept -> type&;

    template<class Rhs>
    requires(std::is_arithmetic_v<Rhs>)
    constexpr auto operator*=(const Rhs& rhs) noexcept -> type&;
    template<class Rhs>
    requires(same_extent_tensors<type, Rhs>)
    constexpr auto operator*=(const Rhs& rhs) noexcept -> type&;

    template<class Rhs>
    requires(std::is_arithmetic_v<Rhs>)
    constexpr auto operator/=(const Rhs& rhs) noexcept -> type&;
    template<class Rhs>
    requires(same_extent_tensors<type, Rhs>)
    constexpr auto operator/=(const Rhs& rhs) noexcept -> type&;

    // template<class Rhs>
    // requires(are_multipliable_tensors<type, Rhs>)
    // constexpr auto right_divide(const Rhs& rhs) noexcept -> type&;
    // template<class Rhs>
    // requires(are_multipliable_tensors<type, Rhs>)
    // constexpr auto left_divide(const Rhs& rhs) noexcept -> type&;
};

template<class Lhs, class Rhs>
requires(are_addable_tensors<Lhs, Rhs>)
constexpr auto operator+(const Lhs& lhs, const Rhs& rhs);

template<plib::utils::FixedString S, class Lhs, class Rhs>
requires(plib::math::is_tensor<Lhs> && plib::math::is_tensor<Rhs>)
constexpr auto tensor_product(plib::math::EquationString<S> e, const Lhs& lhs, const Rhs& rhs);

}

#include "tensor_core.tpp"

#endif // PLIB_MATH_TENSOR_CORE_HPP
