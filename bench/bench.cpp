#include <benchmark/benchmark.h>

#include <array>
#include <type_traits>
#include <random>
#include <cstddef>

#include <plib/math/equation_string.hpp>
#include <plib/math/extent.hpp>
#include <plib/math/tensor_core.hpp>

template<class Ty>
using uniform_dist_t = std::conditional_t<
    std::is_floating_point_v<Ty>,
    std::uniform_real_distribution<Ty>,
    std::uniform_int_distribution<Ty>
>;

template<class Ty, std::size_t N>
static void fill(std::array<Ty, N>& arr, Ty min, Ty max) {
    std::mt19937 rng(42);
    uniform_dist_t<Ty> d(min, max);

    for (auto& e : arr) {
        e = d(rng);
    }
}

static void BM_TensorAdd(benchmark::State &state) {
    using extent_type = plib::math::Extent<16, 16, 16>;
    using tensor_type = plib::math::Tensor<int, extent_type>;

    tensor_type lhs{};
    tensor_type rhs{};

    fill(lhs.data, 0, 100);
    fill(rhs.data, 0, 100);

    for (auto _ : state) {
        benchmark::DoNotOptimize(lhs);
        benchmark::DoNotOptimize(rhs);
        auto result = lhs + rhs;
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
}


template<class Ty, std::size_t N>
constexpr auto add(const std::array<Ty, N>& lhs, const std::array<Ty, N>& rhs) {
    std::array<Ty, N> mat [[indeterminate]];

    for (int i{}; i < lhs.size(); i++) {
        mat[i] = lhs[i] + rhs[i];
    }

    return mat;
}

static void BM_ArrayAdd(benchmark::State& state) {
    using tensor_type = std::array<int, 4096>;

    tensor_type mat;
    tensor_type mat2;

    fill(mat, 0, 50);
    fill(mat2, 10, 37);

    for (auto _ : state) {
        benchmark::DoNotOptimize(mat);
        benchmark::DoNotOptimize(mat2);
        auto result = add(mat, mat2);
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
}

static void BM_TensorProductOuter(benchmark::State& state) {
    using lhs_extent_type = plib::math::Extent<16, 16>;
    using rhs_extent_type = plib::math::Extent<16, 16>;
    using lhs_type = plib::math::Tensor<int, lhs_extent_type>;
    using rhs_type = plib::math::Tensor<int, rhs_extent_type>;

    lhs_type lhs{};
    rhs_type rhs{};

    fill(lhs.data, 0, 100);
    fill(rhs.data, 0, 100);

    using plib::math::operator""_eq;
    for (auto _ : state) {
        benchmark::DoNotOptimize(lhs);
        benchmark::DoNotOptimize(rhs);
        auto result = plib::math::tensor_product("ij,kl->ijkl"_eq, lhs, rhs);
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * lhs_extent_type::size() * rhs_extent_type::size());
}

static void BM_TensorProductContraction(benchmark::State& state) {
    using lhs_extent_type = plib::math::Extent<16, 16, 16>;
    using rhs_extent_type = plib::math::Extent<16, 16, 16>;
    using lhs_type = plib::math::Tensor<int, lhs_extent_type>;
    using rhs_type = plib::math::Tensor<int, rhs_extent_type>;

    lhs_type lhs{};
    rhs_type rhs{};

    fill(lhs.data, 0, 100);
    fill(rhs.data, 0, 100);

    using plib::math::operator""_eq;
    constexpr std::size_t output_size = 16 * 16;
    constexpr std::size_t compression_size = 16 * 16;
    for (auto _ : state) {
        benchmark::DoNotOptimize(lhs);
        benchmark::DoNotOptimize(rhs);
        auto result = plib::math::tensor_product("ijk,ijl->kl"_eq, lhs, rhs);
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * output_size * compression_size);
}


static void Noop(benchmark::State& state) {
    int x = 0;
    for (auto _ : state) {
        benchmark::DoNotOptimize(x);   // forces the loop body to exist
    }
}

BENCHMARK(Noop);
BENCHMARK(BM_TensorAdd);
BENCHMARK(BM_ArrayAdd);
BENCHMARK(BM_TensorProductOuter);
BENCHMARK(BM_TensorProductContraction);
