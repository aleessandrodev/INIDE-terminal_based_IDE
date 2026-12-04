#include <string>
#include "global.h"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include "codeLine.h"
#include "language.h"
#include <cstdio>
#include <filesystem>
#include "error.h"
#include "platform.h"
#include "console.h"

void compile(std::string nameFile, std::string o){
    
    fileName = nameFile;
    
    if(obtainExtansion(nameFile) != "cpp"){
        
        printsl("\033[31mWARNING\033[0m: the following file has extension '." + obtainExtansion(nameFile) + "' (" + extensionFile.at(obtainExtansion(nameFile)) + ")\n");
        printsl("Do you want to compile it anyway? [Y/N] ");
        
        while(true){
            char a;
            std::cin >> a;
            
            if(a == 'n' || a == 'N') return;
            if(a == 'y' || a == 'Y') break;
        }
        
    }
        
    if(nameFile == o){
        if(removeExtension(nameFile) == "none"){
            o += "_output";
        }else{
            o = removeExtension(fileName);
        }
    }
    
    
    std::string oCommand = "g++ " + nameFile + " -o " + o;
    
    outputName = o;
    

    setOutput(oCommand + " 2>&1", "r");
    checkError();
    consoleCommand(oCommand);
}

void run(std::string o){
    
    if(!std::filesystem::exists(o)) return;
    
    std::string extension = obtainExtansion(o);
    
    
    std::string oCommand = o;
    std::string linuxPrefix = "./";
    
    
    if(!std::filesystem::exists(linuxPrefix + removeExtension(o))) return;
    if(!onPlatformLinux) linuxPrefix = "";
    
    if(extension == "none"){
        oCommand = linuxPrefix + o;
    }else if(extension == "py"){
        oCommand = "python " + linuxPrefix + o;
        setOutput(oCommand + " 2>&1", "r");
        checkError();
    }else if(extension == "java"){
        oCommand = "javac " + linuxPrefix + o + " && java " + removeExtension(o);
        setOutput(oCommand + " 2>&1", "r");
        checkError();
    }else{
        
        oCommand = linuxPrefix + removeExtension(o);
    }

    consoleCommand(oCommand);
}



