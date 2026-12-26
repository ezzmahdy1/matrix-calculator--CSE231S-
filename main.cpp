#include "IOvalidation.h"
#include "multPow.h"
#include "detTranspose.h"
#include "addSub.h"
#include "invDiv.h"



int main(){
    mat matrix1;
    mat matrix2;
    mat res;
    complex<float> Dres=0;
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
            res= multiplyMatrix(matrix1,matrix2);
            printMatrix(res);
            break;
        case '^':
            res= powerMatrix(matrix1,pow);
            printMatrix(res);
            break;
        case 'D':
            Dres= determinant(matrix1);
            cout<<parseComplexOut(Dres) ;
            break;
        case 'T':
            res= transpose(matrix1);
            printMatrix(res);
            break;
        case '+':
            res=addMat(matrix1,matrix2);
            printMatrix(res);
            break;
        case '-':
            res=subtractMat(matrix1,matrix2);
            printMatrix(res);
            break;
        case 'I':
            res=inverse(matrix1);
            printMatrix(res);
            break;
        case '/':
            res=divide(matrix1,matrix2);
            printMatrix(res);
            break;
        
            
    };
         
    
    return 0;

    
    
}
