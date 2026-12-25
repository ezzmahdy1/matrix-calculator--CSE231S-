#include "detTranspose.h"

// using Gaussian Elimination method
// formula is make the upper trigonal matrix and take digonal multiplcation and multiply by (-1)power factor=swaps
complex<float> determinant(mat a)
{
    int swaps = 0;
    for (int c = 0; c < a.size(); c++)
    {
        int pivot = c;
        float max = abs(a[c][c]);
        for (int r = c + 1; r < a.size(); r++)
        {
            float value = abs(a[r][c]); // get max value in raw
            if (value > max)
            {
                max = value;
                pivot = r;
            }
        }
        if (max == 0.0)
        {
            return 0.0; // if all element equal 0 (zeros matrix)  =>  det=0
        }
        if (pivot != c)
        {
            swap(a[c], a[pivot]);
            swaps++; // swaps to get upper trigonal matrix
        }
        for (int i = c + 1; i < a.size(); i++)
        {

            complex<float> factor = a[i][c] / a[c][c]; // factor that get  upper trigonal matrix
            for (int j = c; j < a.size(); j++)
            {

                a[i][j] -= factor * a[c][j]; // get upper trigonal matrix
            }
        }
    }
    complex<float> det = (swaps % 2 == 0) ? 1.0 : -1.0;
    for (int i = 0; i < a.size(); i++)
    {
        det *= a[i][i]; // multiplying digonals and multiply ((-1)power(swaps)=>det)========math formila
    }
    return det;
}
mat transpose(const mat &a)
{
    if (a.empty())
        return {};
    int rows = a.size();    // row
    int cols = a[0].size(); // column
    mat result(cols, vector<complex<float>>(rows));
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result[j][i] = a[i][j];
        }
    }
    return result;
}


