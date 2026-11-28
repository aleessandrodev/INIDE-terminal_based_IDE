#include "codeLine.h"
#include "cursor.h"

void bracketsAutocomplete(int ch){
    if(ch == 40){
        commands[cursorPos.y].insert(cursorPos.x+1, 1, (char)ch+1);
    }else if(ch == 91 || ch == 123){
        commands[cursorPos.y].insert(cursorPos.x+1, 1, (char)ch+2);
    }
    
}