#pragma

#include <complex>
#include <stdexcept>
#include <vector>

using mat = vector<vector<complex<float>>>;



mat multiplyMatrix(
    const mat& matrixA,
    const mat& matrixB
);

mat powerMatrix(
    const mat& matrixA,
    int exponent
);