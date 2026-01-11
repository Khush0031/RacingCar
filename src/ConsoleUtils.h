#ifndef CONSOLE_UTILS_H
#define CONSOLE_UTILS_H

#include <windows.h>
#include <iostream>

#define SCREEN_WIDTH 90
#define SCREEN_HEIGHT 26
#define WIN_WIDTH 70

class ConsoleUtils {
public:
    static void gotoxy(int x, int y);
    static void setCursor(bool visible, DWORD size);
    static void drawBorder();
    static void clearScreen();
    static HANDLE console;
    
    // We can also expose some color methods if needed in future
};

#endif // CONSOLE_UTILS_H
