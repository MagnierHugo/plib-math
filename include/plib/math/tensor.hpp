#pragma once
#ifndef PLIB_MATH_TENSOR_HPP
#define PLIB_MATH_TENSOR_HPP

#include <plib/config.hpp>

#ifndef PLIB_MODULE
#include <array>
#include <concepts>
#include <cstddef>
#include <plib/math/extent.hpp>
#include <type_traits>
#endif

PLIB_EXPORT namespace plib::math {

    template <class T>
    concept is_tensor = requires(T value) {
        typename T::value_type;
        typename T::extent_type;
        typename T::data_type;
        requires std::same_as<std::remove_cvref_t<decltype(value.data)>, typename T::data_type>;
        requires is_extent<typename T::extent_type>;
    };

    template <class Lhs, class Rhs>
    concept same_extent_tensors = is_tensor<Lhs> && is_tensor<Rhs> &&
                                  (Lhs::extent_type::extent() == Rhs::extent_type::extent());

    template <class Lhs, class Rhs>
    concept are_addable_tensors = same_extent_tensors<Lhs, Rhs>;

    template <class T, class Extent>
        requires is_extent<Extent> && std::is_arithmetic_v<T>
    struct Tensor {
        using type = Tensor<T, Extent>;
        using value_type = T;
        using extent_type = Extent;
        using data_type = std::array<value_type, extent_type::size()>;

        data_type data{};

        constexpr Tensor &operator=(const type &rhs) noexcept = default;

        template <class Rhs>
            requires same_extent_tensors<type, Rhs>
        constexpr Tensor &operator=(const Rhs &rhs) noexcept {
            for (std::size_t i = 0; i < extent_type::size(); ++i) {
                data[i] = static_cast<value_type>(rhs.data[i]);
            }
            return *this;
        }

        template <class Rhs>
            requires std::is_arithmetic_v<Rhs>
        constexpr Tensor &operator+=(Rhs rhs) noexcept {
            for (auto &value : data) {
                value += static_cast<value_type>(rhs);
            }
            return *this;
        }

        template <class Rhs>
            requires same_extent_tensors<type, Rhs>
        constexpr Tensor &operator+=(const Rhs &rhs) noexcept {
            for (std::size_t i = 0; i < extent_type::size(); ++i) {
                data[i] += static_cast<value_type>(rhs.data[i]);
            }
            return *this;
        }

        template <class Rhs>
            requires std::is_arithmetic_v<Rhs>
        constexpr Tensor &operator-=(Rhs rhs) noexcept {
            for (auto &value : data) {
                value -= static_cast<value_type>(rhs);
            }
            return *this;
        }

        template <class Rhs>
            requires same_extent_tensors<type, Rhs>
        constexpr Tensor &operator-=(const Rhs &rhs) noexcept {
            for (std::size_t i = 0; i < extent_type::size(); ++i) {
                data[i] -= static_cast<value_type>(rhs.data[i]);
            }
            return *this;
        }

        template <class Rhs>
            requires std::is_arithmetic_v<Rhs>
        constexpr Tensor &operator*=(Rhs rhs) noexcept {
            for (auto &value : data) {
                value *= static_cast<value_type>(rhs);
            }
            return *this;
        }

        template <class Rhs>
            requires same_extent_tensors<type, Rhs>
        constexpr Tensor &operator*=(const Rhs &rhs) noexcept {
            for (std::size_t i = 0; i < extent_type::size(); ++i) {
                data[i] *= static_cast<value_type>(rhs.data[i]);
            }
            return *this;
        }

        template <class Rhs>
            requires std::is_arithmetic_v<Rhs>
        constexpr Tensor &operator/=(Rhs rhs) noexcept {
            for (auto &value : data) {
                value /= static_cast<value_type>(rhs);
            }
            return *this;
        }

        template <class Rhs>
            requires same_extent_tensors<type, Rhs>
        constexpr Tensor &operator/=(const Rhs &rhs) noexcept {
            for (std::size_t i = 0; i < extent_type::size(); ++i) {
                data[i] /= static_cast<value_type>(rhs.data[i]);
            }
            return *this;
        }
    };

    template <class Lhs, class Rhs>
        requires are_addable_tensors<Lhs, Rhs>
    PLIB_NO_DISCARD constexpr auto operator+(const Lhs &lhs, const Rhs &rhs) {
        using value_type = decltype(lhs.data[0] + rhs.data[0]);
        using result_type = Tensor<value_type, typename Lhs::extent_type>;

        result_type result{};
        for (std::size_t i = 0; i < Lhs::extent_type::size(); ++i) {
            result.data[i] = lhs.data[i] + rhs.data[i];
        }
        return result;
    }

} // namespace plib::math

#endif // PLIB_MATH_TENSOR_HPP
