#include "snake.h"
#include "globals.h"
#include <iostream>
using namespace std;


snakenode::snakenode(int x,int y)
{
    xpos=x;
    ypos=y;
    next=nullptr;
    prev=nullptr;
}

Snake::Snake() {
    head = NULL;
    tail = NULL;
    dirx=1;
    diry=0;
    for (int i = 0; i < 4; i++)  // Constructor which initialize snake of size 4, in the middle of the grid
    {
        addsegment(9 - i, 18);  // Adjusted initial snake position to fit new grid
    }
    loadsnaketextures();
}
Snake::~Snake(){unloadsnaketextures();}

void Snake::newsnake()
{
    head=nullptr;
    tail=nullptr;
    size=0;
    dirx=1;
    dirx=0;
    Snake();
}

void Snake::addsegment(int x,int y)                               // Adds a new segment/node at tail and initialises its coordinates with values of x and y
{
    if(size==0)
    { 
        snakenode* temp = new snakenode(x,y);
        head=temp;
        tail=temp;
        size++;
        updatesnake();
        return;
    }
    if (size==1)
    {
        snakenode* temp = new snakenode(x,y);
        head->next=temp;
        temp->prev=head;
        tail=temp;
        size++;
        updatesnake();
        return;
    }
    snakenode* temp = new snakenode(x,y);
    temp->prev=tail;
    tail->next=temp;
    tail=temp;
    size++;
    updatesnake();
    return;


}

void Snake::updatesnake()                                         // Traverses through the snake and changes the celltype of the cells(in the grid) 
{    
                                                                   // that each node/segment corresponds to
    snakenode* temp = head;  
    
    grid[temp->xpos][temp->ypos].celltype = HEAD;
    temp = temp->next;

    while (temp != nullptr)
    {
        if (temp->next == nullptr)
            grid[temp->xpos][temp->ypos].celltype = TAIL;
        else
            grid[temp->xpos][temp->ypos].celltype = BODY;
        temp = temp->next;
    }
    return;
}


void Snake::changedirection(arrow newdirection)                   // Changes the moving direction of the Head of the snake
{
    if(newdirection==UP)
    {
        dirx=0;
        diry=-1;
    }
    else if(newdirection==DOWN)
    {
        dirx=0;
        diry=1;
    }
    else if(newdirection==LEFT)
    {
        dirx=-1;
        diry=0;
    }
    else if(newdirection==RIGHT)
    {
        dirx=1;
        diry=0;
    }

}

bool Snake::movesnake()
{
    //printSnakeDebugInfo();
    snakenode* temp = head;
    prevX = temp->xpos;                                        // prev variables will always store the coordinates of the current node
    prevY = temp->ypos;                           // which will be used to update coodinates of the next node

    temp->xpos += dirx;                                        // updating the coordinates of head in the moving direction
    temp->ypos += diry;
    head =temp;
    temp = temp->next;

    while (temp != nullptr)                                       // This Loop is updating the coordinates of the current node with the previous node till we reach the tail
    {
        short int currentX = temp->xpos;
        short int currentY = temp->ypos;

        temp->xpos = prevX;
        temp->ypos = prevY;

        prevX = currentX;
        prevY = currentY;

        if (temp->next == nullptr)
        {
            tail = temp;  
        }

        temp = temp->next;
    }                                                         // After the end of this loop prev variables will have the coordinates that represented the previous tail node

    grid[prevX][prevY].celltype = EMPTY;                      // EMPTY-ing the cell that represented the previous tail 

    if(checkbodycollision() == true || checkwallcollision()==true )
    {                                                         // after successfully moving the snake , immediately checking if the Head has collided or not
        cout << "gameover";
        return false;
    }
    updatesnake();
    return true;
}

void Snake::loadsnaketextures()
{
    Image snakeheadup = LoadImage("assets/snakeheadup.png"); // Loads an apple image
    headup= LoadTextureFromImage(snakeheadup);
    UnloadImage(snakeheadup);

    Image snakeheaddown = LoadImage("assets/snakeheaddown.png"); // Loads an apple image
    headdown= LoadTextureFromImage(snakeheaddown);
    UnloadImage(snakeheaddown);

    Image snakeheadleft = LoadImage("assets/snakeheadleft.png"); // Loads an apple image
    headleft= LoadTextureFromImage(snakeheadleft);
    UnloadImage(snakeheadleft);

    Image snakeheadright = LoadImage("assets/snakeheadright.png"); // Loads an apple image
    headright= LoadTextureFromImage(snakeheadright);
    UnloadImage(snakeheadright);

    Image turn_1 = LoadImage("assets/turn1.png"); // Loads an apple image
    turn1= LoadTextureFromImage(turn_1);
    UnloadImage(turn_1);

    Image turn_2 = LoadImage("assets/turn2.png"); // Loads an apple image
    turn2= LoadTextureFromImage(turn_2);
    UnloadImage(turn_2);

    Image turn_3 = LoadImage("assets/turn3.png"); // Loads an apple image
    turn3= LoadTextureFromImage(turn_3);
    UnloadImage(turn_3);

    Image turn_4 = LoadImage("assets/turn4.png"); // Loads an apple image
    turn4= LoadTextureFromImage(turn_4);
    UnloadImage(turn_4);

    Image snakehor = LoadImage("assets/snakehori.png"); // Loads an apple image
    snakehori= LoadTextureFromImage(snakehor);
    UnloadImage(snakehor);

    Image snakever = LoadImage("assets/snakevert.png"); // Loads an apple image
    snakevert= LoadTextureFromImage(snakever);
    UnloadImage(snakever);

    Image  tail1 = LoadImage("assets/tailup.png"); // Loads an apple image
    tailup= LoadTextureFromImage(tail1 );
    UnloadImage(tail1 );

    Image tail2 = LoadImage("assets/taildown.png"); // Loads an apple image
    taildown= LoadTextureFromImage(tail2);
    UnloadImage(tail2);

    Image tail3 = LoadImage("assets/tailleft.png"); // Loads an apple image
    tailleft= LoadTextureFromImage(tail3 );
    UnloadImage(tail3 );

    Image tail4 = LoadImage("assets/tailright.png"); // Loads an apple image
    tailright= LoadTextureFromImage(tail4);
    UnloadImage(tail4);

    bite=LoadSound("assets/applebitetrim.mp3");
    wallhit=LoadSound("assets/wallhit.mp3");

}

void Snake::unloadsnaketextures()
{
    UnloadTexture(headup);  
    UnloadTexture(headdown);  
    UnloadTexture(headleft);  
    UnloadTexture(headright);  
    UnloadTexture(turn1);
    UnloadTexture(turn2);
    UnloadTexture(turn3);
    UnloadTexture(turn4);
    UnloadTexture(tailup);
    UnloadTexture(taildown);
    UnloadTexture(tailright);
    UnloadTexture(tailleft);
    UnloadTexture(snakehori);
    UnloadTexture(snakevert);
    UnloadSound(bite);
}

void Snake::drawsnake()                                          
{
    snakenode* temp= head;

    if(dirx==0 && diry==-1)
    {
    DrawTexture(headup,temp->xpos*cellsize,temp->ypos*cellsize,WHITE);
    
    }
    else if(dirx==0 && diry==1)
    {
    DrawTexture(headdown,temp->xpos*cellsize,temp->ypos*cellsize,WHITE);
    
    }
    else if(dirx==-1 && diry==0)
    {
    DrawTexture(headleft,temp->xpos*cellsize,temp->ypos*cellsize,WHITE);
    
    }
    else if(dirx==1 && diry==0)
    {
    DrawTexture(headright,temp->xpos*cellsize,temp->ypos*cellsize,WHITE);
    
    }


    temp=temp->next;
    while (temp != nullptr)
    {
    bool drawn = false;

    turnx1 = temp->xpos - temp->prev->xpos;
    turny1 = temp->ypos - temp->prev->ypos;

    // ---------- TAIL ----------
    if (tail == temp)
    {
        if (turny1 == 1)
            DrawTexture(taildown, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
        else if (turny1 == -1)
            DrawTexture(tailup, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
        else if (turnx1 == 1)
            DrawTexture(tailright, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
        else if (turnx1 == -1)
            DrawTexture(tailleft, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
        temp = temp->next;
        continue;
    }

    turnx2 = temp->xpos - temp->next->xpos;
    turny2 = temp->ypos - temp->next->ypos;

    // ---------- TURN PIECES ----------
    if (!drawn && turnx1 == 1 && turnx2 != -1)
    {
        if (turny2 == 1)
        {
            DrawTexture(turn4, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
            drawn = true;
        }
        else if (turny2 == -1)
        {
            DrawTexture(turn2, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
            drawn = true;
        }
    }

    if (!drawn && turnx1 == -1 && turnx2 != 1)
    {
        if (turny2 == 1)
        {
            DrawTexture(turn3, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
            drawn = true;
        }
        else if (turny2 == -1)
        {
            DrawTexture(turn1, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
            drawn = true;
        }
    }

    if (!drawn && turny1 == 1 && turny2 != -1)
    {
        if (turnx2 == 1)
        {
            DrawTexture(turn4, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
            drawn = true;
        }
        else if (turnx2 == -1)
        {
            DrawTexture(turn3, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
            drawn = true;
        }
    }

    if (!drawn && turny1 == -1 && turny2 != 1)
    {
        if (turnx2 == 1)
        {
            DrawTexture(turn2, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
            drawn = true;
        }
        else if (turnx2 == -1)
        {
            DrawTexture(turn1, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
            drawn = true;
        }
    }

    // ---------- STRAIGHT BODY ----------
    if (!drawn)
    {
        if (turny1 != 0)
            DrawTexture(snakevert, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
        else
            DrawTexture(snakehori, temp->xpos*cellsize, temp->ypos*cellsize, WHITE);
    }

    temp = temp->next;
    }

    return;
}

void Snake::addsegmentattail()
{
    addsegment(prevX,prevY);

}


void Snake::playbitesound()
{
    PlaySound(bite);
}
void Snake::playwallhitsound()
{
    PlaySound(wallhit);
}
short int Snake::headx()
{return head->xpos;}
short int Snake::heady()
{return head->ypos;}

//-->  COLLISION CHECKS
bool Snake::checkbodycollision()
{
    if(grid[head->xpos][head->ypos].celltype==BODY ||grid[head->xpos][head->ypos].celltype==TAIL)
    {
        cout << "Body collision detected at (" << head->xpos << ", " << head->ypos << ")\n";
        return true;
    }
    return false;
}
bool Snake::checkwallcollision()
{
    if(grid[head->xpos][head->ypos].celltype==WALL )
    {
        cout << "Wall collision detected at (" << head->xpos << ", " << head->ypos << ")\n";
        return true;
    }
    return false;
}