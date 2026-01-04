#pragma once
#include "globals.h"

class Food {
public:
    Food();
    ~Food();

    void draw();
    short getx();
    short gety();

private:
    void generatefood();
    short x, y;
    Texture2D texture;
};
