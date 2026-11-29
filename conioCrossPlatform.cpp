#include "conioCrossPlatform.h"

#ifndef _WIN32
#include <termios.h>
#include <unistd.h>
#include <poll.h>
#include <cstdio>


static int readByte(int timeoutMs){
    struct pollfd pfd = { STDIN_FILENO, POLLIN, 0 };
    if(poll(&pfd, 1, timeoutMs) <= 0) return -1;

    unsigned char c;
    if(read(STDIN_FILENO, &c, 1) != 1) return -1;
    return c;
}

int _getch(void){

    static int pending = -1;
    if(pending != -1){
        int p = pending;
        pending = -1;
        return p;
    }

    fflush(stdout);

    struct termios old;
    if(tcgetattr(STDIN_FILENO, &old) != 0){
        return getchar();
    }

    struct termios raw = old;
    raw.c_lflag &= ~(ICANON | ECHO | ISIG);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);

    int ch = readByte(-1);

    if(ch == 27){
        int c2 = readByte(50);
        if(c2 == '[' || c2 == 'O'){
            int c3 = readByte(50);
            switch(c3){
                case 'A': ch = 224; pending = 72; break;
                case 'B': ch = 224; pending = 80; break;
                case 'C': ch = 224; pending = 77; break;
                case 'D': ch = 224; pending = 75; break;
                default:
                    if(c3 >= '0' && c3 <= '9'){

                        int x;
                        while((x = readByte(50)) != -1 && x != '~') {}
                        ch = 224;
                        pending = (c3 == '3') ? 83 : 0;
                    }else{
                        ch = 224;
                        pending = 0;
                    }
            }
        }
        
    }else if(ch == 10){
        ch = 13;
    }else if(ch == 127){
        ch = 8;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &old);
    return ch;
}
#endif