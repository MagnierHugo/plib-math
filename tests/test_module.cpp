#include <catch2/catch_test_macros.hpp>

import plib.math;

TEST_CASE("square multiplies a value by itself (module form)", "[math][module]")
{
    REQUIRE(plib::math::square(3) == 9);
    REQUIRE(plib::math::square(1.5) == 2.25);
}

TEST_CASE("padded_count pads to a multiple of the lane count (module form)", "[math][module]")
{
    REQUIRE(plib::math::padded_count(5, 4) == 8);
    REQUIRE(plib::math::padded_count(8, 4) == 8);
}
