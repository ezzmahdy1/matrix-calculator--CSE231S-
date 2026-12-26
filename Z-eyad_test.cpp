#include "detTranspose.h"
#include "IOvalidation.h"

int main(){
    //base case
    mat a={{1,-2.5},{4,5.2}};
    cout<<parseComplexOut(determinant(a))<<endl;
    printMatrix(transpose(a));

    //complex case
    a= {
        {{1, 2}, {-2.5, 3.5}, {3, -1}},
        {{4, -2}, {5.25, 1.5}, {6, 4}},
        {{7, 3}, {8, -5}, {9.12, 2.2}}
    };
    cout<<parseComplexOut(determinant(a))<<endl;
    printMatrix(transpose(a));


}