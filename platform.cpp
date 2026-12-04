#include "platform.h"
#include <iostream>
#include <cstdio>

#ifndef NOMINMAX
    #define NOMINMAX
#endif

#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #define NOMINMAX
    #include <windows.h>
#else
    #include <sys/ioctl.h>
    #include <termios.h>
    #include <unistd.h>
    #include <poll.h>
#endif





void platformInit(){
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    if(GetConsoleMode(h, &mode)){
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}


void clearScreen(){
    std::cout << "\033[2J\033[3J\033[H" << std::flush;
}


void setTitle(const std::string& title){
    std::cout << "\033]0;" << title << "\007" << std::flush;
}


void moveCursor(int x, int y){
    std::cout << "\033[" << (y + 1) << ";" << (x + 1) << "H" << std::flush;
}


int getConsoleRows(){
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if(GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)){
        return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    }
    return 24;
#else
    struct winsize ws;
    if(ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_row > 0){
        return ws.ws_row;
    }
    return 24;
#endif
}


Vector2 getCursorPosition(){
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if(GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)){
        return { csbi.dwCursorPosition.X, csbi.dwCursorPosition.Y };
    }
    return { -1, -1 };
#else
    struct termios old;
    if(tcgetattr(STDIN_FILENO, &old) != 0) return { -1, -1 };

    struct termios raw = old;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);

    std::cout << "\033[6n" << std::flush;

    std::string resp;
    struct pollfd pfd = { STDIN_FILENO, POLLIN, 0 };
    char c;
    while(poll(&pfd, 1, 100) > 0 && read(STDIN_FILENO, &c, 1) == 1){
        resp += c;
        if(c == 'R') break;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &old);

    size_t p = resp.find("\033[");
    int row, col;
    if(p != std::string::npos && sscanf(resp.c_str() + p, "\033[%d;%dR", &row, &col) == 2){
        return { col - 1, row - 1 };
    }
    return { -1, -1 };
#endif
}
