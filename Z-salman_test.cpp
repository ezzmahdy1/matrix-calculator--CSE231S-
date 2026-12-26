#include "multPow.h"
#include "IOvalidation.h"
#include "detTranspose.h"

int main(){
    //base casses
    mat a ={{1,-2.5},{4,5.2}};
    mat b ={{3,2.3},{2.1,-5}};
    printMatrix(powerMatrix(a,2));
    printMatrix(multiplyMatrix(a,b));

    //complex case
    a = {
        {{1, 2}, {-2.5, 3.5}, {3, -1}},
        {{4, -2}, {5.25, 1.5}, {6, 4}},
        {{7, 3}, {8, -5}, {9.12, 2.2}}
    };

    b = {
        {{3, -1}, {4.2, 2}, {10.2, 3}},
        {{12, 4}, {-1, -2.5}, {0, 1}},
        {{67, -3}, {2, 6}, {13, -4}}
    };
    printMatrix(powerMatrix(a,2));
    printMatrix(multiplyMatrix(a,b));




}