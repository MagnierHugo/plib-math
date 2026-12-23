#pragma once
#ifndef PLIB_MATH_TENSOR_LOG_HPP
#define PLIB_MATH_TENSOR_LOG_HPP

#include <plib/config.hpp>

#ifndef PLIB_MODULE
#include <meta>
#include <print>
#include <string>

#include <plib/math/tensor_core.hpp>
#endif

PLIB_EXPORT namespace plib::math {

/// Prints tensor type information and values to standard output.
template<class Ty>
requires(is_tensor<Ty>)
auto tensor_log(const Ty& tensor) -> void {
    constexpr auto make_string = []() consteval -> const char* {
        using namespace std::meta;

        std::string value_type_string{display_string_of(dealias(^^typename Ty::value_type))};
        std::string extent_type_string{display_string_of(dealias(^^typename Ty::extent_type))};

        std::string result = "\
Tensor\n\
    - ValueType  : " + value_type_string + "\n\
    - ExtentType : " + extent_type_string + "\n\
    - Values     : {}";

        return std::define_static_string(result);
    };

    std::println(make_string(), tensor.data);
}

} // namespace plib::math

#endif // PLIB_MATH_TENSOR_LOG_HPP
