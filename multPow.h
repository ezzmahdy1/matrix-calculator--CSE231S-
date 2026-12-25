#pragma

#include <complex>
#include <stdexcept>
#include <vector>

using namespace std;
using mat = vector<vector<complex<float>>>;



mat multiplyMatrix(
    const mat& matrixA,
    const mat& matrixB
);

mat powerMatrix(
    const mat& matrixA,
    int exponent
);