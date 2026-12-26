#include "addSub.h"

mat addMat(mat matrix1,mat matrix2 ){
    mat result;

    for (int i=0;i<matrix1.size();i++){
        vector<complex<float>> row;
        for (int j=0;j<matrix1.at(0).size();j++){
            row.push_back(matrix1[i][j]+matrix2[i][j]);
        }
        result.push_back(row);
    }

    return result;
}

mat subtractMat(mat matrix1,mat matrix2){
    mat result;

    for (int i=0;i<matrix1.size();i++){
        vector<complex<float>> row;
        for (int j=0;j<matrix1.at(0).size();j++){
            row.push_back(matrix1[i][j]-matrix2[i][j]);
        }
        result.push_back(row);
    }

    return result;
}