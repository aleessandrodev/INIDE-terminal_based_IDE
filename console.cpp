#include <conio.h>
#include <string>
#include <iostream>
#include <cstdlib>
#include <windows.h>
#include "read.h"
#include "global.h"

int consoleCommand(std::string line){
    
    
    return system(("(" + line + ")" + " 2>nul").c_str());;
    
}

int getConsoleRows(){
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return csbi.srWindow.Bottom - csbi.srWindow.Top+1;
    
}