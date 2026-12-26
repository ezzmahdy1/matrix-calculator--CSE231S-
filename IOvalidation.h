#pragma

#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <cstdlib>
#include <exception>
#include <complex>
#include <limits>
#include "detTranspose.h"


using namespace std;
using mat = vector<vector<complex<float>>>;


string numToString(float num);

complex <float> parseComplexIn (string input);

string parseComplexOut (complex <float> no);

mat parseIn(string input);

void printMatrix(mat matrix);

void setInputs( mat& matrix1,mat& matrix2,char& op, int& pow);

