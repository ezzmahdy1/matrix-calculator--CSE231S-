#include "IOvalidation.h"

using namespace std;
using mat = vector<vector<complex<float>>>; 


string numToString(float num) {
    stringstream ss;
    ss << num;
    return ss.str();
}

complex <float> parseComplexIn (string input){  //A+Bi -> complex
    size_t pos = input.find_last_of("+-");

    if(input.back()!= 'i'){
        for (int i=0;i<input.size();i++){ //A +A -A
            if (i==0 &&  (input[i]=='.' || isdigit(input[i])==1  || input[i]== '-' || input[i]=='+' ) );
            else if (isdigit(input[i])==0 && input[i]!='.'){
                throw runtime_error ("ERROR");
            }
        }
        return {stof(input.c_str()),0} ;
    }
    if (input.front()=='i'){//i
        return {0,1};
    }
    
    else if(input=="-i"){
        return{0,-1};
    }

    input.pop_back(); //A+B

    if(pos == string::npos || pos==0){ // 3 5 -5
        return {0,stof(input.c_str() ) };
    }

    string real=input.substr(0,pos).c_str(); //A
    string imag=input.substr(pos).c_str(); //+B

    if (imag=="+"||imag=="-"){ //A+i A-i
        imag+="1";
    }

    return {
        stof(real),
        stof(imag)
    };

}

string parseComplexOut (complex <float> no){ // complex -> A+Bi
    string out="";
    float A= no.real();
    float B=no.imag();
    if (B==0){
        if (A==0){
            return "0";
        }
        else{
            out+=numToString(A);
            return out;
        }
    }
    else if (B==1 || B==-1){ //B= i or -i
        if (A==0){ // i or -i
            if (B==1){
                return out+="i";
            }
            else{
                return out+="-i";
            }
        }
        else{ //A != 0
            if (B==1){
                return out+=numToString(A)+"+i";
            }
            if(B==-1){
                return out+= numToString(A)+"-i";
            }
        }
    }
    else if(B>0){ //A+Bi
        if (A==0){  
            return out+=numToString(B)+"i";    
        }
        return out+=numToString(A)+"+"+numToString(B)+"i";
    }
    else{ //A-Bi
        if (A==0){
            return out+=numToString(B)+"i";    
        }
        return out+=numToString(A)+numToString(B)+"i";
    }

    return out;

}

mat parseIn(string input){ //string -> matrix  || [1 2 3;4 5 6;7 8 9]

    
    input.erase(0,1);
    input.pop_back(); // 1 2 3;4 5 6;7 8 9

    if (input.empty()){
        throw runtime_error ("ERROR");
    }


    mat matrix;
    vector <complex<float>> row;
    stringstream rowDiv (input);
    string sRow;
    string element;
    int noColumns=0;

    while (getline(rowDiv,sRow,';')){ //1 2 3
        stringstream eleDiv (sRow);
        while (eleDiv >> element ){ //1
            row.push_back(parseComplexIn(element));
            
        } 
        // row ={1,2,3}
    if (matrix.size() != 0 && noColumns != row.size()) {
        throw runtime_error("ERROR");
    }
        

        noColumns=row.size();
        matrix.push_back(row); //matrix = {{1,2,3},...}
        row.clear();
    }
    return matrix;
}

void printMatrix(mat matrix){ // matrix -> output [1 2 3;4 5 6;7 8 9]
    cout<<"[ ";
    for (int i =0;i<matrix.size();i++){
        for (int j=0 ;j<matrix.at(i).size();j++){
            complex <float> z =matrix.at(i).at(j);
            cout<<parseComplexOut(z)<<" ";
        }
        if (i!=matrix.size()-1){
            cout<<"; ";
        }
    }
    cout<<"]"<<endl;
    return;

}


void setInputs( mat& matrix1,mat& matrix2,char& op, int& pow){
    string input;
    getline(cin,input);
    matrix1 = parseIn(input);
    cin>>op;
    if (cin.fail()){
        throw runtime_error("ERROR");
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (op=='+'||op=='-'){
        getline(cin,input);
        matrix2= parseIn(input);

        int col1=matrix1.at(0).size()+1;
        int col2=matrix2.at(0).size()+1;
        int row1=matrix1.size()+1;
        int row2=matrix2.size()+1;

        if (col1!=col2 || row1!=row2 ){
            throw runtime_error("ERROR");
        }
        return;

    }
    else if(op=='*'||op=='/'){
        getline(cin,input);
        matrix2= parseIn(input);
        complex <float> zero =(0,0);

        int col1=matrix1.at(0).size();
        int row2=matrix2.size();
        if (col1!=row2){
            throw runtime_error("ERROR");
        }
        if  (op=='/'){
            int col2 = matrix2.at(0).size()+1;
            if (row2!=col2 || determinant(matrix2)==zero){  // if determinant = 0 then it throws an error
                throw runtime_error("ERROR");
            }
                                                                                

        }
        return;
    }

    else if (op=='^'){
         int col=matrix1.at(0).size()+1;
        int row=matrix1.size()+1;
        if (col!=row){
            throw runtime_error("ERROR");
        }
        cin>>pow;
        if (cin.fail()||pow<=0){
            throw runtime_error("ERROR");
        }
        return;
    }

    else if(op=='D'){
        int col=matrix1.at(0).size()+1;
        int row=matrix1.size()+1;
        if (col!=row){
            throw runtime_error("ERROR");
        }
        return;
    }

    else if(op=='T'){
        return;
    }

    else if(op=='I'){
        int col=matrix1.at(0).size()+1;
        complex <float> zero =(0,0);
        int row=matrix1.size()+1;
        if (col!=row || determinant(matrix1)==zero){ //same as one above
            throw runtime_error("ERROR");
        }

        return;
    }
    else {
        throw runtime_error("ERROR");
    }
    

}

