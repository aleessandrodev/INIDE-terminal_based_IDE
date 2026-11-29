#pragma once

#ifdef _WIN32
    #include <conio.h>
#else
    int _getch(void);
#endif