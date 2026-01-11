#ifndef CAR_H
#define CAR_H

class Car {
public:
    Car();
    void draw();
    void erase();
    void moveLeft();
    void moveRight();
    int getPos() const { return carPos; }
    void setPos(int pos) { carPos = pos; }

private:
    int carPos;
    char carModel[4][4];
};

#endif // CAR_H
