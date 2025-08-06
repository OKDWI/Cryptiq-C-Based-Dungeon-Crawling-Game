# Dungeon Quiz Game

## Overview

Dungeon Quiz Game is a C-based terminal game that combines dungeon exploration with quiz challenges. Players navigate through a dungeon, encounter monsters, and must answer quiz questions to progress. The game features a simple text-based interface and is designed for fun and learning.

## Features

- **Dungeon Exploration:** Move through a grid-based dungeon map.
- **Monsters:** Encounter various monsters with unique behaviors.
- **Quiz Challenges:** Answer questions to defeat monsters and unlock new areas.
- **Player Progression:** Track your health, score, and progress.
- **Text Rendering:** Simple, readable text interface for easy play.

## How to Compile and Run

1. **Open Command Prompt**  
    Navigate to the project folder containing all the `.c` and `.h` files.
    ```
    cd path\to\dungeon_quiz_game
    ```

2. **Compile the Game**  
    Run the following command:
    ```
    gcc main.c dungeon.c monster.c question.c player.c render.c utils.c -o dungeon_game.exe
    ```

3. **Run the Game**  
    Double-click `dungeon_game.exe` or run it from the command prompt:
    ```
    dungeon_game.exe
    ```

4. **Scaling the Window**  
    For the best rendering experience,minimize the game screen contents by using `Ctrl + -` after maximizing your terminal window to fit the game's output.

## Requirements

- GCC compiler (MinGW recommended for Windows)
- Command Prompt or compatible terminal

## Notes

- All game data and questions are included in the source files.
- No external dependencies required.

Enjoy exploring the dungeon and testing your knowledge!