#include "conioCrossPlatform.h"
#include <string>
#include <iostream>
#include <cstdlib>
#include <fstream>
#include "read.h"
#include "global.h"
#include "console.h"
#include "platform.h"

int consoleCommand(std::string line){
    
    if(line.empty())return -1;
    std::string command = "(" + line + ") 2>&1 ";
    //system(command.c_str());
    
    std::string output = "";
    
    FILE* pipe = popen(command.c_str(), "r");
    char buf[256];
    
    if(pipe == nullptr) return -1;
    while(fgets(buf, sizeof(buf), pipe)){
        output += buf;
        std::cout << buf;
    }
    
    int exitCode = pclose(pipe);
    
    consoleLogMemorize(output);
    return exitCode;
    

}

std::fstream logConsole;

void createConsoleLog(){
    logConsole.open("console.log", std::ios::in | std::ios::out | std::ios::trunc);
}

void printsl(std::string text){
    std::cout << text;
    if(!logConsole.is_open()) return;
    logConsole << text << std::flush;
}

void scansl(std::string& value){
    std::cin >> value;
    if(!logConsole.is_open()) return;
    logConsole << value << "\n" << std::flush;
}

void printConsole(){
    //clearScreen();
    logConsole.clear(); 
    logConsole.seekg(0, std::ios::beg);
    
    if(!logConsole.is_open()) return;
    std::string line = "";
    while(std::getline(logConsole, line)){
        std::cout << line << "\n" << std::flush;
    }
    
    logConsole.clear();
    logConsole.seekp(0, std::ios::end);
    
}

void consoleLogMemorize(std::string text){
    logConsole << text << std::flush;
}