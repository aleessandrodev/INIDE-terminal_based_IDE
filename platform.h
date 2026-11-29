#pragma once

#include <string>
#include "cursor.h"


#ifdef _WIN32
    const bool onPlatformLinux = false;
#else
    const bool onPlatformLinux = true;
#endif


void platformInit();
void clearScreen();
void setTitle(const std::string& title); 
void moveCursor(int x, int y);
int  getConsoleRows();
Vector2 getCursorPosition();
