#include "invDiv.h"
#include "detTranspose.h"
#include "multPow.h"
#include "IOvalidation.h"

int main(){
    //base case
    mat a={{1,-2.5},{4,5.2}};
    mat b={{-1,2.3},{6,21}};
    printMatrix(inverse(a));
    printMatrix(divide(a,b));

    //complex case
    a= {
        {{1, 2}, {3, -1}},
        {{2, 0.5}, {-1, 1}}
    };

    b = {
        {{2, 1}, {1, -1}},
        {{3, 2}, {4, -1}}
    };
    printMatrix(inverse(a));
    printMatrix(divide(a,b));
}