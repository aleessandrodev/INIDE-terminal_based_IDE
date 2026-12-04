#include <iostream>
#include <vector>
#include "conioCrossPlatform.h"
#include <string>
#include "platform.h"
#include "read.h"
#include "cursor.h"
#include "codeLine.h"
#include "global.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include "runner.h"
#include "write.h"
#include "fileIO.h"
#include "autocomplete.h"
#include "cursor.h"
#include "console.h"


void updateinIDE(){
        
        int ch = _getch();
    
        if(ch == 13){
            
            std::string line = commands[cursorPos.y].substr(cursorPos.x);
            commands[cursorPos.y].erase(cursorPos.x);

            commands.insert(commands.begin() + cursorPos.y + 1, line);

            cursorPos.y++;
            cursorPos.x = 0;
            updateScroll();
            writeIDE();

            int up = getEnd() - cursorPos.y;
            std::cout << "\033[" << up << "A";

            writeLine();
        }else if(ch == 8){
            
            if(cursorPos.x > 0){
                commands[cursorPos.y].erase(cursorPos.x-1, 1);
                
                //std::cout << "\b \b";
                if(cursorPos.x > 0) cursorPos.x--;
                updateScroll();
                writeLine();
            }else{
                if(cursorPos.y != 0){
                    if((size_t)cursorPos.y < commands.size()){
                        
                        int posX = commands[cursorPos.y-1].size();
                        
                        commands[cursorPos.y-1] += commands[cursorPos.y];
                        commands.erase(commands.begin() + cursorPos.y);
                        
                        cursorPos.y--;
                        cursorPos.x = posX;
                        updateScroll();
                        writeIDE();
                        
                    }
                    
                }
            }
            
        }else if(ch == 9){
            for(int i = 0; i < 4; i++){
                //commands[cursorPos.y] += "";
                commands[cursorPos.y].insert(cursorPos.x+i, 1, ' ');
                
                
            }
            cursorPos.x += 4;
            writeLine();
            
        }else if(ch == 27){
            status = ideStatus::IDEcommands;
            clearScreen();
            printConsole();
            
            
        }else if(ch == 224 || ch == 0){
            int arrow = _getch();
            
            switch(arrow){
                case 72: //SU
                    if(cursorPos.y > 0){
                        
                        cursorPos.y--;
                        if(cursorPos.x > (int)commands[cursorPos.y].size()){
                            cursorPos.x = commands[cursorPos.y].size();
                        }else{
                            size_t newX = 0;
                            for(size_t i = 0; i < commands[cursorPos.y].size(); i++){
                                if(commands[cursorPos.y][i] == ' ') break;
                                newX++;
                            }
                            cursorPos.x = newX;
                        }
                        if(updateScroll()) writeIDE();
                    }

                    break;
                case 80: //GIU
                    if(cursorPos.y < (int)commands.size()-1){
                        cursorPos.y++;
                        if(cursorPos.x > (int)commands[cursorPos.y].size()){
                            cursorPos.x = commands[cursorPos.y].size();
                        }else{
                            size_t newX = 0;
                            for(size_t i = 0; i < commands[cursorPos.y].size(); i++){
                                if(commands[cursorPos.y][i] == ' ') break;
                                newX++;
                            }
                            cursorPos.x = newX;
                        }
                        if(updateScroll()) writeIDE();
                    }
                    break;
                case 75: //SINISTRA
                    if(cursorPos.x > 0) cursorPos.x--;
                    break;
                case 77: //DESTRA
                    if(cursorPos.x < (int)commands[cursorPos.y].size()) cursorPos.x++;
                    break;
                case 83:
                    if(cursorPos.x < (int)commands[cursorPos.y].size()){
                        commands[cursorPos.y].erase(cursorPos.x, 1);
                        writeLine();
                    }
                    break;
            }
            
        }else{
            //line += static_cast<char>(ch);
            
            if(ch >= 32 && ch <= 127){
                
                commands[cursorPos.y].insert(cursorPos.x, 1,static_cast<char>(ch));
                bracketsAutocomplete(ch);
                cursorPos.x++;
                writeLine();
            
            }
            //std::cout << static_cast<char>(ch);
            
        }    
        
        
        
        
}


std::string draw_ideCommands;
void update_ideCommands(){
    static std::string command = "";
    
    std::cout << "\033[94m";
    std::cout << command;
    std::cout << "\033[0m";
    
    
    int ch = _getch();

        if(ch == 27){
            command = "";
            
        }

    if(ch == 13){
        std::transform(command.begin(), command.end(), command.begin(), [](unsigned char c){ return std::tolower(c); });
        
        consoleLogMemorize("\033[94m" + command + "\033[0m");
        
        int e = _getch(); 
        if(e == 27){
            command = "";
            
        }

        if(command == "s"){
            
            save();
            
        }else if(command == "q"){
            
            exit(0);
        }else if(command == "b"){
            
            status = ideStatus::inIDE;
            writeIDE();
            
        }else if(command == "c"){
            printsl("\noutput file name: ");
            
                
            
            scansl(outputName);
            
            //std::cout << "\n";
            save();
            compile(fileName, outputName);
            
            
        }else if(command == "cr"){
            
            printsl("\noutput file name: ");
            scansl(outputName);
            
            
            //std::cout << "\n";
            save();
            compile(fileName, outputName);
            run(outputName);
            
            
            
        }else if(command == "ac"){
    
            //std::cout << "\n";
            save();
            compile(fileName, fileName);

            
        }else if(command == "acr"){

            //std::cout << "\n";
            save();
            compile(fileName, fileName);
            run(outputName);
    
        }else if(command == "r"){
            printsl("\nfile name: ");
            std::string n;
            scansl(n);

            //std::cout << "\n";
            run(n);
       
        }else if(command == "ar"){
                     
            run(fileName);
        
        }else if(command == "cf"){
            printsl("\nfile name (including extension): ");
            std::string n;
            scansl(n);
            std::ofstream newfile(n);
         
        }else if(command == "of"){
            printsl("\nfile name (including extension): ");
            scansl(fileName);
            
            openFile(fileName);
            
            status = ideStatus::inIDE;
            
            writeIDE();
        
        }else if(command == "sfe"){
            printsl("\nextension to search: ");
            std::string e;
            scansl(e);
            
            std::string c = "dir /b *." + e;
            
            system(c.c_str());
                     
        }else if(command == "sfn"){
            printsl("\nname to search: ");
            std::string n;
            scansl(n);
            
            std::string c = "dir /b " + n + ".*";
            
            system(c.c_str());
           
        }else if(command == "el"){
            printsl("\n");
            system("echo %ERRORLEVEL%");
          
        }else if(command == "hlp"){
            printsl("\n:q    ->  QUIT");
            printsl("\n:s    ->  SAVE");
            printsl("\n:b    ->  BACK");
            printsl("\n:c    ->  COMPILE");
            printsl("\n:r    ->  RUN");
            printsl("\n:cr   ->  COMPILE AND RUN");
            printsl("\n:ac   ->  AUTO COMPILE");
            printsl("\n:acr  ->  AUTO COMPILE AND RUN");
            printsl("\n:el   ->  ERROR LEVEL");
            printsl("\n:sfe  ->  SEARCH FILE BY EXTENSION");
            printsl("\n:sfn  ->  SEARCH FILE BY NAME");
            printsl("\n:cf   ->  CREATE FILE");
            printsl("\n:of   ->  OPEN FILE");
       
        }else{
            
            printsl("\n");
            
            if(consoleCommand(command)){
                printsl("\033[31m\nUnknown command.\033[0m\n");
                printsl("Type 'hlp' for help.");
            }

        }
        
        command = "";
        
        functionCursorY = getCursorPosition().y + 1; 
        consoleLogMemorize("\n");
    }else if(ch == 27){
        
        status = ideStatus::inIDE;
        writeIDE();
        
    }else if(ch ==  8){
        if(!command.empty()){
            command.pop_back();
            std::cout << "\b \b" << std::flush;
            
        }
        
    }else if(ch == 0 || ch == 224){
        
        _getch();
    }else{
        if(ch >= 32 && ch < 127){
            command += static_cast<char>(ch);
        }
    }
   
}
