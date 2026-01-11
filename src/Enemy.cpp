#include "Enemy.h"
#include "ConsoleUtils.h"
#include <cstdlib>
#include <iostream>

Enemy::Enemy() {
    active = false;
    enemyY = 0;
    enemyX = 0;
}

void Enemy::genEnemy() {
    enemyX = 17 + rand() % (33);
}

void Enemy::draw() {
    if (active) {
        ConsoleUtils::gotoxy(enemyX, enemyY);     std::cout << "****";
        ConsoleUtils::gotoxy(enemyX, enemyY + 1); std::cout << " ** ";
        ConsoleUtils::gotoxy(enemyX, enemyY + 2); std::cout << "****";
        ConsoleUtils::gotoxy(enemyX, enemyY + 3); std::cout << " ** ";
    }
}

void Enemy::erase() {
    if (active) {
        for (int i = 0; i < 4; i++) {
            ConsoleUtils::gotoxy(enemyX, enemyY + i); std::cout << "    ";
        }
    }
}

void Enemy::reset() {
    erase();
    enemyY = 1;
    genEnemy();
}

void Enemy::move() {
    if (active) {
        enemyY++;
    }
}
