#include "IOvalidation.h"
#include "multPow.h"



int main(){
    mat matrix1;
    mat matrix2;
    mat res;
    char op;
    int pow;

    try{
        setInputs(matrix1,matrix2,op,pow);
    }
    catch (const exception& e){
       cout<<e.what();
       return 0;
    } 
    switch (op){
        case '*':
            res=multiplyMatrix(matrix1,matrix2);
            break;
        case '^':
            res=powerMatrix(matrix1,pow);
            break;
    };
    printMatrix(res);     
    
    return 0;

    
    
}
