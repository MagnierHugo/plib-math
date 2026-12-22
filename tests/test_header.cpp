#include <catch2/catch_test_macros.hpp>

#include <array>
#include <cstddef>
#include <plib/math/equation_string.hpp>
#include <plib/math/extent.hpp>
#include <plib/math/tensor_core.hpp>

TEST_CASE("Extent computes rank, size, and indices (header form)", "[math]") {
    using extent_type = plib::math::Extent<2, 3, 4>;

    STATIC_REQUIRE(extent_type::rank() == 3);
    STATIC_REQUIRE(extent_type::size() == 24);
    STATIC_REQUIRE(extent_type::extent() == std::array<std::size_t, 3>{2, 3, 4});

    REQUIRE(extent_type::index_to_indices(0) == std::array<std::size_t, 3>{0, 0, 0});
    REQUIRE(extent_type::index_to_indices(23) == std::array<std::size_t, 3>{1, 2, 3});
}

TEST_CASE("Tensor performs scalar and tensor arithmetic (header form)", "[math]") {
    using tensor_type = plib::math::Tensor<int, plib::math::Extent<2, 2>>;

    tensor_type lhs{{1, 2, 3, 4}};
    tensor_type rhs{{5, 6, 7, 8}};

    lhs += 2;
    REQUIRE(lhs.data == std::array<int, 4>{3, 4, 5, 6});

    lhs += rhs;
    REQUIRE(lhs.data == std::array<int, 4>{8, 10, 12, 14});

    lhs *= 2;
    REQUIRE(lhs.data == std::array<int, 4>{16, 20, 24, 28});

    const auto sum = rhs + lhs;
    REQUIRE(sum.data == std::array<int, 4>{21, 26, 31, 36});
}

TEST_CASE("EquationString computes tensor equation metadata (header form)", "[math]") {
    using namespace plib::math;
    constexpr auto equation = "ijk,jlm->iklm"_eq;

    constexpr auto compression = equation.compression();
    constexpr auto dimension_map = equation.dimension_map();

    using compression_type = decltype(compression);
    using dimension_map_type = decltype(dimension_map);

    STATIC_REQUIRE(equation.lhs == "ijk");
    STATIC_REQUIRE(equation.rhs == "jlm");
    STATIC_REQUIRE(equation.output == "iklm");
    STATIC_REQUIRE(equation.compression() == compression_type{ { 1, 0 } });
    STATIC_REQUIRE(equation.dimension_map() == dimension_map_type{ 0, 2, 4, 5 });
}

TEST_CASE("Tensor computes an outer product (header form)", "[math]") {
    using namespace plib::math;
    using lhs_type = Tensor<int, Extent<2, 2>>;
    using rhs_type = Tensor<int, Extent<2, 2>>;

    constexpr lhs_type lhs{{1, 2, 3, 4}};
    constexpr rhs_type rhs{{5, 6, 7, 8}};
    constexpr auto result = tensor_product("ij,kl->ijkl"_eq, lhs, rhs);

    STATIC_REQUIRE(result.data == std::array<int, 16>{
        5, 6, 7, 8, 10, 12, 14, 16,
        15, 18, 21, 24, 20, 24, 28, 32
    });
    REQUIRE(result.data == std::array<int, 16>{
        5, 6, 7, 8, 10, 12, 14, 16,
        15, 18, 21, 24, 20, 24, 28, 32
    });
}

TEST_CASE("Tensor contracts shared dimensions (header form)", "[math]") {
    using namespace plib::math;
    using lhs_type = Tensor<int, Extent<2, 2, 2>>;
    using rhs_type = Tensor<int, Extent<2, 2, 2>>;

    constexpr lhs_type lhs{{1, 2, 3, 4, 5, 6, 7, 8}};
    constexpr rhs_type rhs{{9, 10, 11, 12, 13, 14, 15, 16}};
    constexpr auto result = tensor_product("ijk,ijl->kl"_eq, lhs, rhs);

    STATIC_REQUIRE(result.data == std::array<int, 4>{212, 228, 260, 280});
    REQUIRE(result.data == std::array<int, 4>{212, 228, 260, 280});
}
