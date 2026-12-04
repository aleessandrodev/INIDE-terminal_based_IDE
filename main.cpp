#include <iostream>
#include <vector>
#include <string>
#include "read.h"
#include "write.h"
#include "cursor.h"
#include "codeLine.h"
#include "global.h"
#include "console.h"
#include "fileIO.h"
#include "cursor.h"
#include "SyntaxHighlighting.h"
#include "platform.h"

ideStatus status = IDEcommands;

int main(int argc, char* argv[])
{
    
    platformInit();
    clearScreen();
    createConsoleLog();
    
    initColors();
    
    if(argc >= 2){
        openFile(argv[1]);
        
    }
    
    bool edit = true;
    
    void SetCursor();
    
    //std::cout << "\033[?25l";
    
    setTitle("INIDE");
    
    while(edit){
        
        
        
        //system("cls");
        int gutter = std::to_string(commands.size()).size() + 3;
        
        //std:: cout << "\033[J";
        //std::getline(std::cin, line);
        
        //cursorPos.x = getCursorPosition().X;
        //cursorPos.y = getCursorPosition().Y;
        
        
        
        switch(status){
            case ideStatus::inIDE:
            
                setTitle(("INIDE - " + fileName).c_str());
            
                moveCursor((cursorPos.x + gutter), (cursorPos.y - topLine + 2) );
                //writeIDE();
                updateinIDE();
                
                std::cout << "\0337";
                std::cout << "\033[" << getConsoleRows()+1 << ";1H";
                std::cout << "\033[2K" << "col: " << cursorPos.x << " | rig: " << cursorPos.y << " | " << commands.size() << "\033[0m";;
                std::cout << "\0338";
                std::cout << std::flush;
                
                break;
            case ideStatus::IDEcommands:
                
                setTitle("INIDE - functions");
                
                std::cout << "\033[" << getConsoleRows()+1 << ";1H\033[2K";
                
                
                moveCursor(0, functionCursorY);
                
                drawCommands();
                update_ideCommands();

                break;


        }
        
        
        //std:: cout << "\033[J";
        
        //std::cout << "Size: " << commands[cursorPos.y].size() << "\n";
        //std::cout << "Pos Y: " << cursorPos.y << "\n";
        //std::cout << "Pos X: " << cursorPos.x << "\n";

        //y = command.size();
        
        
        
        
    }
    
    
	return 0;
}
