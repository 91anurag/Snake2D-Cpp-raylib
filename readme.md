## How to Build (Compile)

1. Make sure `g++` is in your system PATH
2. Double-click **`build.bat`**
3. After it finishes, `snakeapp.exe` will be created

## Manual Compile
1. g++ src/*.cpp -Iraylib/include -Lraylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm -std=c++17 -o snakeapp.exe
2. ./snakeapp.exe