@echo off
echo Building Snake...

g++ src\*.cpp ^
-I raylib\include ^
-L raylib\lib ^
-lraylib ^
-lopengl32 -lgdi32 -lwinmm ^
-std=c++17 ^
-o snakeapp.exe

pause
