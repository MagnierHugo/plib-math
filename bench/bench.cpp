#include <benchmark/benchmark.h>

#include <plib/math/math.hpp>

static void BM_Square(benchmark::State& state)
{
    double value = 1.0001;
    for (auto _ : state) {
        value = plib::math::square(value);
        benchmark::DoNotOptimize(value);
        value = 1.0001;
    }
}
BENCHMARK(BM_Square);
