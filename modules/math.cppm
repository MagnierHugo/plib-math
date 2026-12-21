module;

#define PLIB_MODULE
#include <plib/config.hpp>

export module plib.math;

import std;
import plib.utils;

extern "C++" {
    #include <plib/math/math.hpp>
}
