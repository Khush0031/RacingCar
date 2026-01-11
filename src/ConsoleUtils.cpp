#include "ConsoleUtils.h"
#include <vector>

HANDLE ConsoleUtils::console = GetStdHandle(STD_OUTPUT_HANDLE);

void ConsoleUtils::gotoxy(int x, int y) {
    COORD CursorPosition;
    CursorPosition.X = x;
    CursorPosition.Y = y;
    SetConsoleCursorPosition(console, CursorPosition);
}

void ConsoleUtils::setCursor(bool visible, DWORD size) {
    if (size == 0) size = 20;
    CONSOLE_CURSOR_INFO lpCursor;
    lpCursor.bVisible = visible;
    lpCursor.dwSize = size;
    SetConsoleCursorInfo(console, &lpCursor);
}

void ConsoleUtils::drawBorder() {
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        for (int j = 0; j < 17; j++) {
            gotoxy(0 + j, i); std::cout << "±";
            gotoxy(WIN_WIDTH - j, i); std::cout << "±";
        }
    }
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        gotoxy(SCREEN_WIDTH, i); std::cout << "±";
    }
}

void ConsoleUtils::clearScreen() {
    system("cls");
}
