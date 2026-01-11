#ifndef GAME_H
#define GAME_H

#include <string>
#include "Car.h"
#include "Enemy.h"

class Game {
public:
    Game();
    void run();

private:
    void play();
    void instructions();
    void gameover();
    void updateScore();
    int collision();
    void drawMenu();
    void handleInput();
    void updateGameLogic();

    Car car;
    Enemy enemies[2];
    int score;
    bool isRunning;
};

#endif // GAME_H
