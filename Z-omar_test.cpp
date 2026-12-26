#include "addSub.h"
#include "IOvalidation.h"
#include "detTranspose.h"

int main(){
    //base casses
    mat matrix1 ={{1,-2.5,3} , {4,5.25,6} ,{7,8,9.12}};
    mat matrix2 ={{3,4.2,10.2} , {12,-1,0} ,{67,2,13}};
    mat result = addMat(matrix1,matrix2);
    mat result2 = subtractMat(matrix1,matrix2);
    printMatrix(result);
    printMatrix(result2);

    //complex case
    mat matrix3 = {
        {{1, 2}, {-2.5, 3.5}, {3, -1}},
        {{4, -2}, {5.25, 1.5}, {6, 4}},
        {{7, 3}, {8, -5}, {9.12, 2.2}}
    };

    mat matrix4 = {
        {{3, -1}, {4.2, 2}, {10.2, 3}},
        {{12, 4}, {-1, -2.5}, {0, 1}},
        {{67, -3}, {2, 6}, {13, -4}}
    };

    printMatrix(addMat(matrix3,matrix4));
    printMatrix(subtractMat(matrix3,matrix4));

    return 0;

}