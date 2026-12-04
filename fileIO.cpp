#include <string>
#include "global.h"
#include <iostream>
#include <fstream>
#include "codeLine.h"
#include "cursor.h"
#include "codeLine.h"
#include "console.h"

void save(){
    
    if(fileName == "none"){
    
        printsl("\nEnter file name: ");
        std::cin >> fileName;
        
    }
    
    std::ofstream file(fileName);
            
    if(!file.is_open()){
        printsl("\n\033[31mError opening file\033[0m\n");
        return;
    }
    
    for(size_t i = 0; i < commands.size(); i++){
        file << commands[i] << "\n";
    }
    
    printsl("\nFile saved successfully\n");
    
}

void openFile(std::string nameFile){
    
    std::ifstream file(nameFile);
    
    if(!file.is_open()){
        printsl("\n\033[33mFile not found, it has been created\033[0m\n");
        std::ofstream newfile(nameFile);
        std::ifstream file(nameFile);


    }
    
    fileName = nameFile;
    
    commands.clear();
   
    cursorPos.y = 0;
    cursorPos.x = 0;
    topLine = 0;
    
    std::string riga = "";
    while(std::getline(file, riga)){
        commands.push_back(riga);
    }
    
    if(commands.empty()) commands.push_back("");
    
}


