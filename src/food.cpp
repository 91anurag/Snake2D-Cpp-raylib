#include"food.h"
#include <iostream>
using namespace std;


Food::Food()
{
    Image apple = LoadImage("assets/apple_pixel1.png"); // Loads an apple image
    texture= LoadTextureFromImage(apple);
    UnloadImage(apple);
    generatefood();
}

Food::~Food()
{
    UnloadTexture(texture);                          
}

void Food::draw()
{
    DrawTexture(texture,x*cellsize,y*cellsize,WHITE); // Draws the image on the window

}

void Food::generatefood()                                   // Generate random x and y coordinates of the food
{
    while(1)
    {
        this->x=GetRandomValue(1,cellcount-2);
        this->y=GetRandomValue(1,cellcount-2);
        if(grid[x][y].celltype==EMPTY)                // Check until the coordinates generated are empty
        {
            grid[x][y].celltype=FOOD;
            break;


        }
    }
    return;

}

short int Food::getx()                                      // To Get x and y coordinates of current position of food
{return x;}
short int Food::gety()
{return y;}