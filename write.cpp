#include <iostream>
#include <vector>
#include "conioCrossPlatform.h"
#include <string>
#include <cmath>
#include "cursor.h"
#include "console.h"
#include "codeLine.h"
#include "read.h"
#include "global.h"
#include "SyntaxHighlighting.h"
#include "error.h"


void writeIDE(){
    
    
    
    std::cout << "\033[H";
    
    int maxSize = std::log10(commands.size()+1)+1;
    
    for(int i = 0; i < maxSize; i++){
        std::cout << " ";
    }
    
    std::cout << " "<< fileName << " | Press ESC for functions " << "\033[K" << "\n";
    
    for(int i = 0; i < maxSize; i++){
        std::cout << " ";
    }
    
    
    std::cout << " ┌──────────────────────────────────" << "\033[K"<< "\n";

    
    for(size_t i = topLine; i < getEnd(); i++){
        
        bool isError = false;
        
        for(size_t j = 0; j < lineError.size(); j++){
        
            if(std::stoi(lineError[j])-1 == (int)i){
                isError = true;
                break;
            }
        
        }
        
        std::string line = commands[i];
        
        if(isError){
        
            line = "\033[41m" + line + "\033[K\033[0m";
            
        }else{
            line = "\033[0m"  + highlightLine(line) + "\033[K\033[0m";
        }
        
        std::cout << i+1;
    
        for(size_t j = 1; j < maxSize - (std::log10(i+1)); j++){
            std::cout << " ";
        }
        
        std::cout << " │ ";
        
        std::cout << line << "\033[K"<< "\n";
        
    }
    
    std::cout << "\033[J";

    
        
}



void writeLine(){

    std::cout << "\r";

    int maxSize = std::log10(commands.size()+1)+1;
    static int oldSize = 1;
    //int maxSize = std::log10(commands.size())+1;
    
    if(maxSize != oldSize){
        oldSize = maxSize;
        writeIDE();
        
        int up = getEnd() - cursorPos.y;
        if(up > 0) std::cout << "\033[" << up << "A\r";
    }
        
    
    
    std::cout << cursorPos.y+1;
    
    for(int j = 1; j < maxSize - (std::log10(cursorPos.y+1)); j++){
        std::cout << " ";
        
    }
    
    
    std::cout << " │ ";
    
    std::cout << highlightLine(commands[cursorPos.y]) << "\033[K";
    
    
    
}



void drawCommands(){
    if(!draw_ideCommands.empty()){
        std::cout << draw_ideCommands;
    }
    
}