#include "IOvalidation.h"
#include "detTranspose.h"

int main(){
    cout << parseComplexIn("4+i")<<' '<< parseComplexIn("-i") <<endl;
    cout <<parseComplexOut({1,2})<<' '<<parseComplexOut({0,-1})<<endl;
    //base case
    mat a= parseIn("[1 -2.5 3;4 5.25 6;7 8 9.12]");
    for (int i =0;i<a.size();i++){
        for (int j=0;j<a.at(0).size();j++){
            cout<<parseComplexOut(a[i][j])<<" ";
        }
        cout<<endl;
    }
    printMatrix(a);

    //complex case
    a= parseIn("[1+2i -2.5-3.5i 3-i; 4-2i 5.25+1.5i 6+4i; 7+3i 8-5i 9.12+2.2i]");
    for (int i =0;i<a.size();i++){
        for (int j=0;j<a.at(0).size();j++){
            cout<<parseComplexOut(a[i][j])<<" ";
        }
        cout<<endl;
    }
    printMatrix(a);

    printMatrix(parseIn("[1 2;3 4 5]"));
    

}