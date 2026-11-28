#include <cstdio>
#include <string>
#include <vector>
#include <iostream>
#include "language.h"
#include "global.h"
#include "debug.h"

FILE* error;
std::string output;

std::vector<std::string>lineError;

void setOutput(std::string command, const char* type){
    output.clear();
    FILE* pipe = popen(command.c_str(), type);
    char buf[256];
    
    if(pipe == nullptr) return;
    while(fgets(buf, sizeof(buf), pipe)){
        
        output += buf;
    }
    
    pclose(pipe);
    

}

void cppError(std::string output){
    lineError.clear();
    std::string pattern = fileName + ":";
    int pos = output.find(pattern);
    
    while(pos != std::string::npos){
        int start = pos+pattern.size();
        std::string numberError = "";
        
        
        for(size_t i = 0; start+i < output.size(); i++){
            if( output[start+i] == '0' ||
                output[start+i] == '1' ||
                output[start+i] == '2' ||
                output[start+i] == '3' ||
                output[start+i] == '4' ||
                output[start+i] == '5' ||
                output[start+i] == '6' ||
                output[start+i] == '7' ||
                output[start+i] == '8' ||
                output[start+i] == '9' 
            ){
                numberError += output[start+i];
                
            }else{
                break;
            }
           
        }
        
        if(numberError != "") lineError.push_back(numberError);
        pos = output.find(pattern, start); 
    }
    
}

void checkError(){
    std::string e = obtainExtansion(fileName);
    
    if(e == "cpp"){
        cppError(output);
        for(int i = 0; i < lineError.size(); i++){
            print_debug(lineError[i]);
        }
    }else if(e == "py"){
        //pyError();
    }else if(e == "java"){
        //javaError();
    }
    
}

