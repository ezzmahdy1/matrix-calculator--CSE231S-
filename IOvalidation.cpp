#include "IOvalidation.h"

using namespace std;
using mat = vector<vector<complex<float>>>;


string numToString(float num) {
    stringstream ss;
    ss << num;
    return ss.str();
}

complex <float> parseComplexIn (string input){
    size_t pos = input.find_last_of("+-");

    if(input.back()!= 'i'){
        for (int i=0;i<input.size();i++){
            if (i==0 &&  (input[i]=='.' || isdigit(input[i])==1  || input[i]== '-' || input[i]=='+' ) );
            else if (isdigit(input[i])==0 && input[i]!='.'){
                throw runtime_error ("ERROR");
            }
        }
        return {stof(input.c_str()),0} ;
    }
    if (input.front()=='i'){
        return {0,1};
    }
    
    else if(input.substr(0,2)=="-i"){
        return{0,-1};
    }

    input.pop_back();

    if(pos == string::npos || pos==0){
        return {0,stof(input.c_str() ) };
    }

    string real=input.substr(0,pos).c_str();
    string imag=input.substr(pos).c_str();

    if (imag=="+"||imag=="-"){
        imag+="1";
    }

    return {
        stof(real),
        stof(imag)
    };

}

string parseComplexOut (complex <float> no){
    string out="";
    if (no.imag()==0){
        if (no.real()==0){
            return "0";
        }
        else{
            out+=numToString(no.real());
            return out;
        }
    }
    else if (no.imag()==1 || no.imag()==-1){
        if (no.real()==0){
            if (no.imag()==1){
                return out+="i";
            }
            else{
                return out+="-i";
            }
        }
        else{
            if (no.imag()==1){
                return out+=numToString(no.real())+"+i";
            }
            if(no.imag()==-1){
                return out+= numToString(no.real())+"-i";
            }
        }
    }
    else if(no.imag()>0){
        if (no.real()==0){
            return out+=numToString(no.imag())+"i";    
        }
        return out+=numToString(no.real())+"+"+numToString(no.imag())+"i";
    }
    else{
        if (no.real()==0){
            return out+=numToString(no.imag())+"i";    
        }
        return out+=numToString(no.real())+numToString(no.imag())+"i";
    }

    return out;

}

mat parseIn(string input){

    
    input.erase(0,1);
    input.pop_back();

    if (input.empty()){
        throw runtime_error ("ERROR");
    }


    mat matrix;
    vector <complex<float>> row;
    stringstream rowDiv (input);
    string sRow;
    string element;
    int noColumns=0;

    while (getline(rowDiv,sRow,';')){
        stringstream eleDiv (sRow);
        while (eleDiv >> element ){
            row.push_back(parseComplexIn(element));
            
        }

    if (matrix.size() != 0 && noColumns != row.size()) {
        throw runtime_error("ERROR");
    }
        

        noColumns=row.size();
        matrix.push_back(row);
        row.clear();
    }
    return matrix;
}

void printMatrix(mat matrix){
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

        int col1=matrix1.at(0).size()+1;
        int row2=matrix2.size()+1;
        if (col1!=row2){
            throw runtime_error("ERROR");
        }
        if  (op=='/'){
            int col2 = matrix2.at(0).size()+1;
                                                                                    if (row2!=col2 || 1==0){  // if determinant = 0 then it throws an error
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
        int row=matrix1.size()+1;
                                                                                        if (col!=row || 1==0){ //same as one above
                                                                                            throw runtime_error("ERROR");
                                                                                        }

        return;
    }
    else {
        throw runtime_error("ERROR");
    }
    

}

