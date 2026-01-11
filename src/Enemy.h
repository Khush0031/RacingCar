#ifndef ENEMY_H
#define ENEMY_H

class Enemy {
public:
    Enemy();
    void genEnemy();
    void draw();
    void erase();
    void reset();
    void move();
    
    int getX() const { return enemyX; }
    int getY() const { return enemyY; }
    bool isActive() const { return active; }
    void setActive(bool isActive) { active = isActive; }

private:
    int enemyX;
    int enemyY;
    bool active;
};

#endif // ENEMY_H
