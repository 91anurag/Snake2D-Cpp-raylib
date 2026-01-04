#include"globals.h"
#include"grid.h"
#include"snake.h"
#include"food.h"
#include"input.h"
#include"timer.h"
#include<iostream>
using namespace std;

int main()
{
    InitWindow(1243,1024,"Snake2D");
    InitAudioDevice();
    SetTargetFPS(60);

    Gridfunc gridfunc;
    Snake* snake=new Snake();
    Food* food= new Food();
    
    float snakespeed=0.17;
    inputqueue input;

    while(WindowShouldClose()==false)
    {
        if(gamestate==GAMEPLAY){
        if(IsKeyPressed(KEY_SPACE))
        {
            ispaused=!ispaused;
        }
        if(ispaused==false)
        {
        if (IsKeyPressed(KEY_RIGHT)) 
        {
            input.enqueue(RIGHT);

        }
        if (IsKeyPressed(KEY_LEFT))
        {
            input.enqueue(LEFT);

        }
        if (IsKeyPressed(KEY_UP)) 
        {
            input.enqueue(UP);

        }
        if (IsKeyPressed(KEY_DOWN)) 
        {
            input.enqueue(DOWN);

        }


        if (intervalpassed(snakespeed))
        {  
            
            if(input.size!=0)
            { 
            snake->changedirection(input.dequeue());
            

            }
            if(snake->movesnake()==false)
            {
                cout<<"gameover";
                snake->playwallhitsound();
                if(gridfunc.checkhighscore()==true)
                {
                    cout<<"highscoretrue";
                    gamestate=SAVESCORE;
                    cout<<"\nsavedscore";
                }
                else
                {
                    cout<<"highscorefalse";
                    gamestate=EXITMENU;
                    gridfunc.playmenu1sound();
                }
                
                
            }
            
            if(snake->headx()==food->getx() && snake->heady()==food->gety())  // If food is eaten by the snake
            {
                snake->addsegmentattail();
                snake->playbitesound();
                gridfunc.score++;
                if(gridfunc.score==2)                                         // Changing snake speed only when food is eaten
                {
                    snakespeed=0.15;

                }
                else if(gridfunc.score==5)
                {
                    snakespeed=0.13;

                }
                else if(gridfunc.score==10)
                {
                    snakespeed=0.1;
                    
                }
                else if(gridfunc.score==15)
                {
                    snakespeed=0.08;
                }
                else if(gridfunc.score==20)
                {
                    snakespeed=0.06;
                    
                }
                delete food;                                                // Delete the eaten food and initialize a new food object
                food= new Food();
            }

        }
        
        }
        }
        else if (gamestate==SAVESCORE)
        {
            if(IsKeyPressed(KEY_BACKSPACE))
            {
                if(gridfunc.playername.size()!=0)
                {
                    gridfunc.playername.pop_back();
                }
            }
            else if(IsKeyPressed(KEY_ENTER))
            {
                gridfunc.updatehighscore();
                gamestate=EXITMENU;
                gridfunc.playmenu1sound();
            }
            else{
            char charinput=GetCharPressed();
            
            if((charinput>=65 && charinput<=90)||(charinput>=97 && charinput<=122))
            {
                if(gridfunc.playername.size()<=9){
                gridfunc.playername.push_back((char)charinput);
                }
                else{
                    gridfunc.playerrorsound();
                }
            }   
            else if(charinput>=48 && charinput<=57)
            {
                if(gridfunc.playername.size()<=9){
                gridfunc.playername.push_back((char)charinput);
                }
                else{
                    gridfunc.playerrorsound();

                }
            }
            }
        
        }
        
        else if(gamestate==EXITMENU)
        {               
                if (IsKeyPressed(KEY_UP)) 
                {
                    gridfunc.menuoption=0 ;
                    gridfunc.playmenu1sound();

                }
                if (IsKeyPressed(KEY_DOWN)) 
                {
                    gridfunc.menuoption=1;
                    gridfunc.playmenu2sound();


                }
                if (IsKeyPressed(KEY_ENTER))
                {
                    gridfunc.playmenu3sound();
                    if(gridfunc.menuoption==0)
                    {
                        cout<<"\npressed playagain";
                        delete food;
                        delete snake;
                        gridfunc.emptyGrid();
                        food= new Food();
                        snake= new Snake();
                        snakespeed=0.17;
                        gridfunc.score=0;
                        input.emptyqueue();
                        gridfunc.emptyplayername();
                        gamestate=GAMEPLAY;
                        

                    }
                    else if(gridfunc.menuoption==1)
                    {
                        cout<<"/n pressed exit";
                        
                        break;
                    }
                }
                   
        }

        BeginDrawing();
        ClearBackground(iceblue);
        gridfunc.drawgrid();
        food->draw();
        snake->drawsnake();
        EndDrawing();
    
    }
    gridfunc.unloadTextures();
    snake->~Snake();
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
