#pragma once
#include "globals.h"

class snakenode {
public:
    short xpos,ypos;
    snakenode* next;
    snakenode* prev;

    snakenode(int x, int y);
};

class Snake {
public:
    Snake();
    ~Snake();

    bool movesnake();
    void newsnake();
    void drawsnake();
    void changedirection(arrow dir);
    void addsegmentattail();

    short headx();
    short heady();

    void playbitesound();
    void playwallhitsound();

private:
    short int size = 0;
    void addsegment(int x, int y);
    void updatesnake();

    bool checkbodycollision();
    bool checkwallcollision();

    void loadsnaketextures();
    void unloadsnaketextures();

    snakenode* head;
    snakenode* tail;

    short dirx,diry;
    short prevX,prevY;
    short int turnx1, turny1;
    short int turnx2, turny2;

    Texture2D headup,headdown,headleft,headright;
    Texture2D turn1, turn2,turn3,turn4;
    Texture2D snakehori,snakevert;
    Texture2D tailup, taildown,tailleft,tailright;

    Sound bite, wallhit;
};
