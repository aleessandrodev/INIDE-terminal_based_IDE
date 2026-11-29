#include "conioCrossPlatform.h"
#include <string>
#include <iostream>
#include <cstdlib>
#include "read.h"
#include "global.h"

int consoleCommand(std::string line){
    
    if(!line.empty()) return system(("(" + line + ")" + " 2>nul").c_str());
    else return -1;

}
