#pragma once
#include "globals.h"

class inputnode {
public:
    arrow direction;
    inputnode* next;
    inputnode* prev;

    inputnode(arrow dir);
};

class inputqueue {
public:
    inputqueue();

    void enqueue(arrow dir);
    arrow dequeue();
    void emptyqueue();

    short size=0;
    arrow currentdirection = RIGHT;

private:
    bool validdirection(arrow dir);

    inputnode* head;
    inputnode* tail;
    short capacity=4;
};
