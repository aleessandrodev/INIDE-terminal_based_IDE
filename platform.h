#pragma once

#include <string>
#include "cursor.h"

void platformInit();
void clearScreen();
void setTitle(const std::string& title); 
void moveCursor(int x, int y);
int  getConsoleRows();
Vector2 getCursorPosition();