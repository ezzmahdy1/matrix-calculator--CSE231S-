#include "IOvalidation.h"




int main(){
    mat matrix1;
    mat matrix2;
    char op;
    int pow;

    try{
        setInputs(matrix1,matrix2,op,pow);
    }
    catch (const exception& e){
       cout<<e.what();
       return 0;
    } 
    printMatrix(matrix1);
    printMatrix(matrix2);
    
    return 0;

    
    
}
