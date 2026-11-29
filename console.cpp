#include "conioCrossPlatform.h"
#include <string>
#include <iostream>
#include <cstdlib>
#include <windows.h>
#include "read.h"
#include "global.h"

int consoleCommand(std::string line){
    
    
    return system(("(" + line + ")" + " 2>nul").c_str());;
    
}
