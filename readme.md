# Snake2D — C++ Game using raylib

## Overview
Snake2D is a classic grid-based Snake game implemented in **C++** using the **raylib** graphics library.  
The project focuses on **game logic, data structures, and correctness**, rather than heavy frameworks.

The game includes smooth movement, collision detection, scoring, and persistent high scores stored in a file.



## Screenshot
![Snake2D Gameplay](screenshot.png)

## Features
- Grid-based Snake movement with real-time rendering
- Doubly linked list representation for the snake body
- Direction buffering to prevent invalid instant reversals

- Modular code structure split across multiple source files

---

## Logic and Design

### Core Design Choices
- **Snake Body**  
  Implemented using a **doubly linked list**, allowing efficient head movement and tail updates.

- **Game Grid**  
  A fixed 2D grid tracks cell states (`EMPTY`, `BODY`, `HEAD`, `TAIL`, `FOOD`, `WALL`) to simplify collision checks.

- **Movement Timing**  
  Snake movement is controlled using a time-based interval instead of frame-based logic, ensuring consistent speed.

- **Input Handling**  
  Direction inputs are buffered using a small queue to avoid illegal direction changes (e.g., left → right instantly).

- **Collision Detection**
  - Wall collision ends the game
  - Self-collision ends the game
  - Food collision increases score and snake length


---

## How to Build (Windows)

- **A working C++ compiler (`g++`)**
- **raylib** (already included in this repository)
 in a terminal.
- Run batch file.
