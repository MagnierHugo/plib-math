// tensor_core.tpp
#pragma once
#ifndef PLIB_MATH_TENSOR_CORE_TPP
#define PLIB_MATH_TENSOR_CORE_TPP

#ifndef PLIB_MATH_TENSOR_CORE_HPP
#error "This file should only be included by tensor_core.hpp"
#include "tensor_core.hpp"
#endif

namespace plib::math
{

//////////////////////////
// -- Member methods -- //
//////////////////////////

// -- Unary arithmetic operators --

template<class Ty, class Extent>
requires(is_extent<Extent> && std::is_arithmetic_v<Ty>)
template<class Rhs>
requires(same_extent_tensors<Tensor<Ty, Extent>, Rhs>)
constexpr auto Tensor<Ty, Extent>::operator=(const Rhs& rhs) noexcept -> type& {
    constexpr auto size = extent_type::size();

    for (std::size_t i{}; i < size; i++) {
        if constexpr (std::is_same_v<value_type, typename Rhs::value_type>) {
            data[i] = rhs.data[i];
        } else {
            data[i] = static_cast<value_type>(rhs.data[i]);
        }
    }

    return *this;
} // function Tensor::operator=(tensor rhs)

template<class Ty, class Extent>
requires(is_extent<Extent> && std::is_arithmetic_v<Ty>)
template<class Rhs>
requires(std::is_arithmetic_v<Rhs>)
constexpr auto Tensor<Ty, Extent>::operator+=(const Rhs& rhs) noexcept -> type& {
    constexpr auto size = extent_type::size();

    for (std::size_t i{}; i < size; i++) {
        if constexpr (std::is_same_v<value_type, Rhs>) {
            data[i] += rhs;
        } else {
            data[i] += static_cast<value_type>(rhs);
        }
    }

    return *this;
} // function Tensor::operator+=(scalar rhs)

template<class Ty, class Extent>
requires(is_extent<Extent> && std::is_arithmetic_v<Ty>)
template<class Rhs>
requires(same_extent_tensors<Tensor<Ty, Extent>, Rhs>)
constexpr auto Tensor<Ty, Extent>::operator+=(const Rhs& rhs) noexcept -> type& {
    constexpr auto size = extent_type::size();

    for (std::size_t i{}; i < size; i++) {
        if constexpr (std::is_same_v<value_type, typename Rhs::value_type>) {
            data[i] += rhs.data[i];
        } else {
            data[i] += static_cast<value_type>(rhs.data[i]);
        }
    }

    return *this;
} // function Tensor::operator+=(tensor rhs)

template<class Ty, class Extent>
requires(is_extent<Extent> && std::is_arithmetic_v<Ty>)
template<class Rhs>
requires(std::is_arithmetic_v<Rhs>)
constexpr auto Tensor<Ty, Extent>::operator-=(const Rhs& rhs) noexcept -> type& {
    constexpr auto size = extent_type::size();

    for (std::size_t i{}; i < size; i++) {
        if constexpr (std::is_same_v<value_type, Rhs>) {
            data[i] -= rhs;
        } else {
            data[i] -= static_cast<value_type>(rhs);
        }
    }

    return *this;
} // function Tensor::operator-=(scalar rhs)

template<class Ty, class Extent>
requires(is_extent<Extent> && std::is_arithmetic_v<Ty>)
template<class Rhs>
requires(same_extent_tensors<Tensor<Ty, Extent>, Rhs>)
constexpr auto Tensor<Ty, Extent>::operator-=(const Rhs& rhs) noexcept -> type& {
    constexpr auto size = extent_type::size();

    for (std::size_t i{}; i < size; i++) {
        if constexpr (std::is_same_v<value_type, typename Rhs::value_type>) {
            data[i] -= rhs.data[i];
        } else {
            data[i] -= static_cast<value_type>(rhs.data[i]);
        }
    }

    return *this;
} // function Tensor::operator-=(tensor rhs)

template<class Ty, class Extent>
requires(is_extent<Extent> && std::is_arithmetic_v<Ty>)
template<class Rhs>
requires(std::is_arithmetic_v<Rhs>)
constexpr auto Tensor<Ty, Extent>::operator*=(const Rhs& rhs) noexcept -> type& {
    constexpr auto size = extent_type::size();

    for (std::size_t i{}; i < size; i++) {
        if constexpr (std::is_same_v<value_type, Rhs>) {
            data[i] *= rhs;
        } else {
            data[i] *= static_cast<value_type>(rhs);
        }
    }

    return *this;
} // function Tensor::operator*=(scalar rhs)

template<class Ty, class Extent>
requires(is_extent<Extent> && std::is_arithmetic_v<Ty>)
template<class Rhs>
requires(same_extent_tensors<Tensor<Ty, Extent>, Rhs>)
constexpr auto Tensor<Ty, Extent>::operator*=(const Rhs& rhs) noexcept -> type& {
    constexpr auto size = extent_type::size();

    for (std::size_t i{}; i < size; i++) {
        if constexpr (std::is_same_v<value_type, typename Rhs::value_type>) {
            data[i] *= rhs.data[i];
        } else {
            data[i] *= static_cast<value_type>(rhs.data[i]);
        }
    }

    return *this;
} // function Tensor::operator*=(tensor rhs)

template<class Ty, class Extent>
requires(is_extent<Extent> && std::is_arithmetic_v<Ty>)
template<class Rhs>
requires(std::is_arithmetic_v<Rhs>)
constexpr auto Tensor<Ty, Extent>::operator/=(const Rhs& rhs) noexcept -> type& {
    constexpr auto size = extent_type::size();

    for (std::size_t i{}; i < size; i++) {
        if constexpr (std::is_same_v<value_type, Rhs>) {
            data[i] /= rhs;
        } else {
            data[i] /= static_cast<value_type>(rhs);
        }
    }

    return *this;
} // function Tensor::operator/=(scalar rhs)

template<class Ty, class Extent>
requires(is_extent<Extent> && std::is_arithmetic_v<Ty>)
template<class Rhs>
requires(same_extent_tensors<Tensor<Ty, Extent>, Rhs>)
constexpr auto Tensor<Ty, Extent>::operator/=(const Rhs& rhs) noexcept -> type& {
    constexpr auto size = extent_type::size();

    for (std::size_t i{}; i < size; i++) {
        if constexpr (std::is_same_v<value_type, typename Rhs::value_type>) {
            data[i] /= rhs.data[i];
        } else {
            data[i] /= static_cast<value_type>(rhs.data[i]);
        }
    }

    return *this;
} // function Tensor::operator/=(tensor rhs)

////////////////////////
// -- Free methods -- //
////////////////////////

// -- Binary arithmetic operators --

template<class Lhs, class Rhs>
requires(are_addable_tensors<Lhs, Rhs>)
constexpr auto operator+(const Lhs& lhs, const Rhs& rhs) {
    using value_type = decltype(lhs.data[0] + rhs.data[0]);
    using result_type = Tensor<value_type, typename Lhs::extent_type>;

    result_type result [[indeterminate]];

    constexpr auto size = Lhs::extent_type::size();
    for (std::size_t i{}; i < size; i++) {
        result.data[i] = lhs.data[i] + rhs.data[i];
    }

    return result;
} // function operator+(tensor lhs, tensor rhs)

// -- Arithmetic functions --

template<plib::utils::FixedString S, class Lhs, class Rhs>
requires(plib::math::is_tensor<Lhs> && plib::math::is_tensor<Rhs>)
constexpr auto tensor_product(plib::math::EquationString<S> e, const Lhs& lhs, const Rhs& rhs) {
    using lhs_extent_type = typename Lhs::extent_type;
    using rhs_extent_type = typename Rhs::extent_type;

    static_assert(e.lhs_rank == lhs_extent_type::rank() && "EquationString does not match the operation");
    static_assert(e.rhs_rank == rhs_extent_type::rank() && "EquationString does not match the operation");

    static constexpr auto [...lhs_extent] = lhs_extent_type::extent();
    static constexpr auto [...rhs_extent] = rhs_extent_type::extent();

    using value_type = decltype(lhs.data[0] * rhs.data[0]);

    if constexpr (e.compressed_rank == 0) {
        using result_extent_type = plib::math::Extent<lhs_extent..., rhs_extent...>;
        using result_type = plib::math::Tensor<value_type, result_extent_type>;

        result_type result [[indeterminate]];

        for (std::size_t i{}; i < lhs_extent_type::size(); i++) {
            for (std::size_t j{}; j < rhs_extent_type::size(); j++) {
                const std::size_t index = i * rhs_extent_type::size() + j;
                result.data[index] = lhs.data[i] * rhs.data[j];
            }
        }

        return result;
    }
    else {
        constexpr auto dimension_map = e.dimension_map();
        constexpr auto lhs_rank = lhs_extent_type::rank();

        static constexpr auto [...extent] = [&]<std::size_t... I>(std::index_sequence<I...>) consteval {
            return std::array<std::size_t, e.output_rank>{
                ([&]() consteval {
                    if constexpr (dimension_map[I] < lhs_rank) {
                        return lhs_extent...[dimension_map[I]];
                    } else {
                        return rhs_extent...[dimension_map[I] - lhs_rank];
                    }
                }())...
            };
        }(std::make_index_sequence<e.output_rank>{});

        using result_extent_type = plib::math::Extent<extent...>;
        using result_type = plib::math::Tensor<value_type, result_extent_type>;
        constexpr auto result_size = result_extent_type::size();
        constexpr auto result_rank = result_extent_type::rank();

        constexpr auto compressed_rank = e.compressed_rank;
        constexpr auto compression_array = e.compression();
        static constexpr auto [...compression] = compression_array;
        using compression_extent_type = plib::math::Extent<lhs_extent...[compression[0]]...>;

        constexpr auto compression_size = compression_extent_type::size();

        result_type result{};

        using lhs_geometry_type = lhs_extent_type::geometry_type;
        using rhs_geometry_type = rhs_extent_type::geometry_type;

        lhs_geometry_type lhs_indices [[indeterminate]];
        rhs_geometry_type rhs_indices [[indeterminate]];

        for (std::size_t i{}; i < result_size; i++) {
            const auto result_indices = result_extent_type::index_to_indices(i);

            // dispatch result indices to the correct operand dimensions
            for (std::size_t j{}; j < result_rank; j++) {
                const auto& d = dimension_map[j];

                if (d < lhs_rank) {
                    lhs_indices[d] = result_indices[j];
                    continue;
                }

                rhs_indices[d - lhs_rank] = result_indices[j];
            }

            for (std::size_t j{}; j < compression_size; j++) {
                const auto compression_indices = compression_extent_type::index_to_indices(j);

                // assign the remainning operand indices to the correct dimensions
                for (std::size_t k{}; k < compressed_rank; k++) {
                    const auto& c = compression_array[k];
                    const auto& index = compression_indices[k];

                    lhs_indices[c[0]] = index;
                    rhs_indices[c[1]] = index;
                }

                const auto lhs_index = std::apply([](const auto& ...xs) { return lhs_extent_type::indices_to_index(xs...); }, lhs_indices);
                const auto rhs_index = std::apply([](const auto& ...xs) { return rhs_extent_type::indices_to_index(xs...); }, rhs_indices);
                result.data[i] += lhs.data[lhs_index] * rhs.data[rhs_index];
            }
        }

        return result;
    };
} // function tensor_product

} // namespace mh::math

#endif