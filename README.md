# plib-math

Math utilities. Depends on `plib-utils`, which is fetched automatically.

## Use it from another project

```cmake
include(FetchContent)
FetchContent_Declare(plib_math
    GIT_REPOSITORY https://github.com/MagnierHugo/plib-math.git
    GIT_TAG        v0.1.0
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(plib_math)
target_link_libraries(app PRIVATE plib::math)   # also gives you plib::utils
```

Use `#include <plib/math/tensor_core.hpp>` or `import plib.math;` (see plib-utils for what the
module form needs). The math library also provides `Extent`, `Tensor`,
`EquationString`, and the existing scalar `square` and `padded_count` helpers.

## Build and test on its own

```sh
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++
cmake --build build
ctest --test-dir build --output-on-failure
```
