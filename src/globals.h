#pragma once
#include "raylib.h"

inline constexpr int cellsize=32;
inline constexpr int cellcount=32;
enum type{BODY,HEAD,TAIL,FOOD,EMPTY,WALL };
enum arrow{UP,DOWN,LEFT,RIGHT};
enum state{ GAMEPLAY,SAVESCORE,EXITMENU};

inline bool ispaused = false;
inline state gamestate = GAMEPLAY;

inline Color iceblue ={181,196,212,255};
inline Color brown ={124,114,109,255};

// grid 
struct cell {
    int x;
    int y;
    type celltype=EMPTY;
};

inline cell grid[cellcount][cellcount];