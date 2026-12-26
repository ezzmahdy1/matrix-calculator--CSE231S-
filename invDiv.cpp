#include "invDiv.h"

mat inverse(mat a)
{
    int n = a.size();
    // B starts as an identity matrix
    mat b(n, vector<complex<float>>(n, 0));
    for (int i = 0; i < n; i++)
        b[i][i] = 1; // The main diagonal is set to 1 while the rest is 0.
    for (int col = 0; col < n; col++)
    {
        // Find the pivot and swap it into place
        int p = col;
        for (int i = col + 1; i < n; i++)
            if (abs(a[i][col]) > abs(a[p][col]))
                p = i;
        swap(a[col], a[p]);
        swap(b[col], b[p]);
        // Make the pivot 1
        complex<float> pivot = a[col][col];
        for (int j = 0; j < n; j++)
        {
            a[col][j] /= pivot;
            b[col][j] /= pivot;
        }
        // Make the rest of the column 0
        for (int i = 0; i < n; i++)
        {
            if (i == col)
                continue;
            complex<float> factor = a[i][col];
            for (int j = 0; j < n; j++)
            {
                a[i][j] -= factor * a[col][j];
                b[i][j] -= factor * b[col][j];
            }
        }
    }
    return b;
}

mat divide(mat a, mat c)
{
    mat k = multiplyMatrix(a, inverse(c));
    return k;
}