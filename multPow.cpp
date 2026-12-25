#include "multPow.h"

using namespace std;


mat multiplyMatrix(
    const mat& matrixA,
    const mat& matrixB
) {
    int rowsA = (int)matrixA.size();        // counts no of rows in A
    int colsA = (int)matrixA[0].size();     // how many elements in row 0 = number of columns
    int rowsB = (int)matrixB.size();
    int colsB = (int)matrixB[0].size();

    

mat result(
    rowsA,
    vector<complex<float>>(colsB, complex<float>(0, 0))       
   // make the result matrix (rowsA x colsB) and fill it with zeros
);

    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            complex<float> sum(0, 0);

            for (int k = 0; k < colsA; k++) {
                complex<float> a = matrixA[i][k];
                complex<float> b = matrixB[k][j];
                sum = sum + (a * b);
            }

            result[i][j] = sum;
        }
    }

    return result;
}

mat powerMatrix(
    const mat& matrixA,
    int exponent
) {
    int rows = (int)matrixA.size();        // counts no of rows in A
    int cols = (int)matrixA[0].size();      // how many elements in row 0 = number of columns

    

    mat current = matrixA;

    for (int step = 1; step < exponent; step++) {
        current = multiplyMatrix(current, matrixA);
    }

    return current;
}