#include <fstream>
#include <string>

std::ofstream dbg("debug.log", std::ios::app);

void print_debug(std::string line){
    dbg << line << std::endl;
}