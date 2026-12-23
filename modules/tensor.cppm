module;

#define PLIB_MODULE
#include <plib/config.hpp>

export module plib.math.tensor;

import std;
import plib.utils;

extern "C++" {
#include <plib/math/equation_string.hpp>
#include <plib/math/extent.hpp>
#include <plib/math/tensor_core.hpp>
#include <plib/math/tensor_log.hpp>
}