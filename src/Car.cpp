#include "Car.h"
#include "ConsoleUtils.h"
#include <iostream>

Car::Car() {
    carPos = -1 + WIN_WIDTH / 2;
    // Initialize car model
    char temp[4][4] = {
        ' ', 'H', 'H', ' ',
        'H', 'H', 'H', 'H',
        ' ', 'H', 'H', ' ',
        'H', 'H', 'H', 'H'
    };
    for(int i=0; i<4; i++) {
        for(int j=0; j<4; j++) {
            carModel[i][j] = temp[i][j];
        }
    }
}

void Car::draw() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            ConsoleUtils::gotoxy(j + carPos, i + 22); std::cout << carModel[i][j];
        }
    }
}

void Car::erase() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            ConsoleUtils::gotoxy(j + carPos, i + 22); std::cout << " ";
        }
    }
}

void Car::moveLeft() {
    if (carPos > 18) {
        erase();
        carPos -= 4;
    }
}

void Car::moveRight() {
    if (carPos < 50) {
        erase();
        carPos += 4;
    }
}
