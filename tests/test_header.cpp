#include <catch2/catch_test_macros.hpp>

#include <plib/math/math.hpp>

TEST_CASE("square multiplies a value by itself (header form)", "[math]")
{
    REQUIRE(plib::math::square(3) == 9);
    REQUIRE(plib::math::square(1.5) == 2.25);
}

TEST_CASE("padded_count pads to a multiple of the lane count (header form)", "[math]")
{
    REQUIRE(plib::math::padded_count(5, 4) == 8);
    REQUIRE(plib::math::padded_count(8, 4) == 8);
}
