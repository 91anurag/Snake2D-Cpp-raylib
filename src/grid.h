#pragma once
#include <vector>
#include <string>
#include "raylib.h"
#include "globals.h"


class Gridfunc {
public: 
    std::string name;
    int score = 0;
    int menuoption = 0;
    Gridfunc();
    void drawgrid();
    void emptyGrid();
    void generateGrid();

    bool checkhighscore();
    void updatehighscore();
    void emptyplayername();
    void unloadTextures();

    void playmenu1sound();
    void playmenu2sound();
    void playmenu3sound();
    void playerrorsound();
    std::vector<char> playername;

private:
    void loadTextures();
    void fetchhighscores();
    void updatehighscorefile();


    Vector2 centerpos(const char* text, int y,float fontsize, float spacing, Font font);

    Texture2D sidebar, textbox;
    Texture2D restart, exitbutton, arrowrt, arrowlt;

    Sound menu1, menu2, menu3, errorsound;
    Font imagineslim, pixantia;

    std::vector<std::pair<std::string,int>> highscoredata;
    
    int totalplayers = 0;
    
};