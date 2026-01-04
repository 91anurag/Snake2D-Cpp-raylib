#include "grid.h"
#include "raylib.h"
#include "globals.h"
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

Gridfunc::Gridfunc()
{ 
    loadTextures();
    generateGrid();
    fetchhighscores();
}

void Gridfunc::loadTextures() {
    
    Image sidebg = LoadImage("assets/wallbg.png");
    sidebar = LoadTextureFromImage(sidebg);
    UnloadImage(sidebg);
    Image textb = LoadImage("assets/stonebox.png");
    textbox = LoadTextureFromImage(textb);
    UnloadImage(textb);
    Image rest = LoadImage("assets/restartbutton.png");
    restart = LoadTextureFromImage(rest);
    UnloadImage(rest);
    Image exitbtn = LoadImage("assets/exitbutton.png");
    exitbutton= LoadTextureFromImage(exitbtn);
    UnloadImage(exitbtn);

    imagineslim= LoadFont("assets/Imagine_Extra_Slim.ttf");
    pixantia= LoadFont("assets/PixAntiqua.ttf");

    Image mark1 = LoadImage("assets/markright.png");
    arrowrt= LoadTextureFromImage(mark1);
    UnloadImage(mark1);
    Image mark2 = LoadImage("assets/markleft.png");
    arrowlt= LoadTextureFromImage(mark2);
    UnloadImage(mark2);
    menu1=LoadSound("assets/gtamenu1.mp3");
    menu2=LoadSound("assets/gtamenu2.mp3");
    menu3=LoadSound("assets/gtamenu3.mp3");
    errorsound=LoadSound("assets/erroraud.mp3");
}

void Gridfunc::unloadTextures() {
    
    UnloadTexture(sidebar);
    UnloadFont(pixantia);
    UnloadTexture(textbox);
    UnloadTexture(restart);
    UnloadTexture(exitbutton);
    UnloadTexture(arrowlt);
    UnloadTexture(arrowrt);
    UnloadSound(menu1);
    UnloadSound(menu2);
    UnloadSound(menu3);
    
}

void Gridfunc::generateGrid()
{
    for (int i = 0; i < cellcount; i++)
    {
        for (int j = 0; j < cellcount; j++)
        {
            if (i == 0 || j == 0 || i == cellcount - 1 || j == cellcount - 1)
            {
                grid[i][j].x = i;
                grid[i][j].y = j;
                grid[i][j].celltype = WALL;
            
            }
            else{
            grid[i][j].x = i;
            grid[i][j].y = j;}
        }
    }
    return;
}

void Gridfunc::emptyGrid()
{
    for(int i=1;i<cellcount-1;i++)
    {
        for(int j=1;j<cellcount-1;j++)
        {
            grid[i][j].celltype=EMPTY;

        }
    }

}

void Gridfunc::fetchhighscores()
{
    ifstream highscorefetch;
    highscorefetch.open("highscore.txt");
    string playername;
    string playerscore;
    while(getline(highscorefetch,playername))
    {
        getline(highscorefetch,playerscore);
        highscoredata.push_back({playername, stoi(playerscore)});
        totalplayers++;

    }
    highscorefetch.close();

}

bool Gridfunc::checkhighscore()
{
    int i = 0;
    bool highscoremet=false;
    if(score!=0){
    while (i < totalplayers) {
    if (highscoredata[i].second < score) { 
        highscoremet=true;
        
    }
    i++;
    }

    if (i == totalplayers && totalplayers<5) {
        highscoremet=true;
    }
    }
    cout<<"\ncheckhighscoreworking";
    if(highscoremet==true)
    {
        return true;
    }
    else
    {
        return false;
    }

}

void Gridfunc::updatehighscore()
{
    name=string(playername.begin(),playername.end()); 
    if(name=="")
    {name="*-*";}   
    int i = 0;
    while (i < totalplayers) {
    if (highscoredata[i].second < score) { 
        highscoredata.insert(highscoredata.begin() + i, make_pair(name, score));
        totalplayers = highscoredata.size();  
        break;
    }
    i++;
    }

    if (totalplayers==i && score != 0 && totalplayers<5) {
        highscoredata.push_back(make_pair(name, score));
        totalplayers = highscoredata.size();   
        
    }
    if(totalplayers>5)
    {
        highscoredata.pop_back();
        totalplayers--;
    }
    updatehighscorefile();
}

void Gridfunc::emptyplayername()
{
    name="-";
    playername.clear();
}

void Gridfunc::updatehighscorefile()
{
    ofstream updatescores;
    updatescores.open("highscore.txt");
    for(int i=0;i<totalplayers;i++)
    {
        updatescores<<highscoredata[i].first<<"\n";
        updatescores<<highscoredata[i].second<<"\n";

    }
    updatescores.close();

}

Vector2 Gridfunc::centerpos(const char *text, int y,float fontsize, float spacing, Font fontname)
{
Vector2 textsize = MeasureTextEx(fontname, text, fontsize, spacing);
return {
    1136 - textsize.x / 2.0f,
    (float)y
};
}

void Gridfunc::drawgrid()
{
    DrawTexture(sidebar,0,0,WHITE);
    DrawTextEx(imagineslim,to_string(score).c_str(),centerpos(to_string(score).c_str(), 95, 50.0f, 3.5f, imagineslim),50.0f, 3.5f, brown);
    DrawTextEx(pixantia,"HIGHSCORES",centerpos("HIGHSCORES", 280, 18.0f, 3.0f, pixantia),18.0f, 3.0f, BLACK);


    for (int i = 0; i < totalplayers; i++)
    {
    int baseY = 335 + i * 62;

    DrawTextEx(
    pixantia,
    highscoredata[i].first.c_str(),
    centerpos(highscoredata[i].first.c_str(), baseY, 17.0f, 3.0f, pixantia),
    20.0f, 3.0f, BLACK
    );

    DrawTextEx(
    pixantia,
    to_string(highscoredata[i].second).c_str(),
    centerpos(to_string(highscoredata[i].second).c_str(), baseY + 21, 17.0f, 3.0f, pixantia),
    20.0f, 3.0f, BLACK
    );
    }

    if(gamestate==EXITMENU)
    {
        
        DrawTexture(restart,1053,850,WHITE);
        DrawTexture(exitbutton,1050,920,WHITE);
        if(menuoption==0)
        {
            DrawTexture(arrowrt,1069,868,WHITE);
            DrawTexture(arrowlt,1178,868,WHITE);
        }
        else
        {
            DrawTexture(arrowrt,1089,938,WHITE);
            DrawTexture(arrowlt,1158,938,WHITE);

        }
    }
    if(gamestate==SAVESCORE)
    {
        DrawTexture(textbox,1069,630,WHITE);
        DrawTextEx(pixantia,"ENTER NAME",centerpos("ENTER NAME",675,16.0,2.5f,pixantia),16.0f,2.5f,brown);
        DrawTextEx(pixantia,string(playername.begin(),playername.end()).c_str(),centerpos(string(playername.begin(),playername.end()).c_str(),700,18.0,2.5f,pixantia),18.0f,2.5f,brown);
        
    }
return;
}

void Gridfunc::playmenu1sound()
{
    PlaySound(menu1);
}
void Gridfunc::playmenu2sound()
{
    PlaySound(menu2);
}
void Gridfunc::playmenu3sound()
{
    PlaySound(menu3);
}
void Gridfunc::playerrorsound()
{
    PlaySound(errorsound);
}