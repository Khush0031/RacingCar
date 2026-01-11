#include "Game.h"
#include "ConsoleUtils.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>

Game::Game() : score(0), isRunning(true) {
    srand((unsigned)time(NULL));
}

void Game::run() {
    ConsoleUtils::setCursor(0, 0);

    do {
        ConsoleUtils::clearScreen();
        drawMenu();
        
        char op = getche();

        if (op == '1') play();
        else if (op == '2') instructions();
        else if (op == '3') exit(0);

    } while (true);
}

void Game::drawMenu() {
    ConsoleUtils::gotoxy(10, 5); std::cout << " -------------------------- ";
    ConsoleUtils::gotoxy(10, 6); std::cout << " |        Car Game        | ";
    ConsoleUtils::gotoxy(10, 7); std::cout << " --------------------------";
    ConsoleUtils::gotoxy(10, 9); std::cout << "1. Start Game";
    ConsoleUtils::gotoxy(10, 10); std::cout << "2. Instructions";
    ConsoleUtils::gotoxy(10, 11); std::cout << "3. Quit";
    ConsoleUtils::gotoxy(10, 13); std::cout << "Select option: ";
}

void Game::play() {
    car.setPos(-1 + WIN_WIDTH / 2);
    score = 0;
    
    // Initialize enemies
    enemies[0].setActive(true);
    enemies[0].reset(); // Will set Y to 1 and gen random X
    enemies[1].setActive(false);
    enemies[1].reset(); // Reset just in case, though inactive

    ConsoleUtils::clearScreen();
    ConsoleUtils::drawBorder();
    updateScore();
    
    // UI setup
    ConsoleUtils::gotoxy(WIN_WIDTH + 7, 2); std::cout << "Car Game";
    ConsoleUtils::gotoxy(WIN_WIDTH + 6, 4); std::cout << "----------";
    ConsoleUtils::gotoxy(WIN_WIDTH + 6, 6); std::cout << "----------";
    ConsoleUtils::gotoxy(WIN_WIDTH + 7, 12); std::cout << "Control ";
    ConsoleUtils::gotoxy(WIN_WIDTH + 7, 13); std::cout << "-------- ";
    ConsoleUtils::gotoxy(WIN_WIDTH + 2, 14); std::cout << " A Key - Left";
    ConsoleUtils::gotoxy(WIN_WIDTH + 2, 15); std::cout << " D Key - Right";

    ConsoleUtils::gotoxy(18, 5); std::cout << "Press any key to start";
    getch();
    ConsoleUtils::gotoxy(18, 5); std::cout << "                      ";

    while (true) {
        if (kbhit()) {
            char ch = getch();
            if (ch == 'a' || ch == 'A') {
                car.moveLeft();
            }
            if (ch == 'd' || ch == 'D') {
                car.moveRight();
            }
            if (ch == 27) break; // Escape
        }

        car.draw();
        enemies[0].draw();
        enemies[1].draw();

        if (collision()) {
            gameover();
            return;
        }

        Sleep(50);
        
        // Erase before moving logic
        enemies[0].erase();
        enemies[1].erase();

        // Game logic for enemies
        if (enemies[0].getY() == 10) {
            if (!enemies[1].isActive()) {
                enemies[1].setActive(true);
                enemies[1].reset(); // Ensure it starts from top
            }
        }

        if (enemies[0].isActive()) enemies[0].move();
        if (enemies[1].isActive()) enemies[1].move();

        if (enemies[0].getY() > SCREEN_HEIGHT - 4) {
            enemies[0].reset();
            score++;
            updateScore();
        }
        if (enemies[1].getY() > SCREEN_HEIGHT - 4) {
            enemies[1].reset();
            score++;
            updateScore();
        }
    }
}

int Game::collision() {
    for (int i = 0; i < 2; i++) {
        if (enemies[i].isActive() && enemies[i].getY() + 4 >= 23) {
            if ((enemies[i].getX() >= car.getPos() && enemies[i].getX() <= car.getPos() + 4) ||
                (enemies[i].getX() + 4 >= car.getPos() && enemies[i].getX() + 4 <= car.getPos() + 4)) {
                return 1;
            }
        }
    }
    return 0;
}

void Game::gameover() {
    ConsoleUtils::clearScreen();
    std::cout << std::endl;
    std::cout << "\t\t--------------------------" << std::endl;
    std::cout << "\t\t-------- Game Over -------" << std::endl;
    std::cout << "\t\t--------------------------" << std::endl << std::endl;
    std::cout << "\t\tScore: " << score << std::endl;
    std::cout << "\t\tPress any key to go back to menu.";
    getch();
}

void Game::updateScore() {
    ConsoleUtils::gotoxy(WIN_WIDTH + 7, 5); std::cout << "Score: " << score << std::endl;
}

void Game::instructions() {
    ConsoleUtils::clearScreen();
    std::cout << "Instructions" << std::endl;
    std::cout << "----------------" << std::endl;
    std::cout << " Avoid Cars by moving left or right." << std::endl;
    std::cout << "\n Press 'a' to move left";
    std::cout << "\n Press 'd' to move right";
    std::cout << "\n Press 'escape' to exit";
    std::cout << "\n\nPress any key to go back to menu";
    getch();
}
