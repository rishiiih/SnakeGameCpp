## C++ Console Snake Game

# Project Overview
This is a complete, playable version of the classic Snake game, built as a C++ console application. It is designed to be a lightweight, single-file project that effectively demonstrates a strong grasp of intermediate C++ programming concepts, making it an ideal portfolio piece for an internship application.

The game runs in any standard Windows terminal (Command Prompt, PowerShell) and uses keyboard input for real-time control. It showcases skills beyond basic data handling, including game loop architecture, state management, and direct console manipulation.

# Features
->Classic Gameplay: Control a growing snake to eat fruit and increase your score.

->Real-time Input: The game responds instantly to player commands without pausing.

->Dynamic Growth: The snake's tail grows longer with each fruit eaten.

->Collision Detection: The game ends if the snake collides with its own tail.

->Screen Wrapping: The snake can travel off one edge of the screen and reappear on the opposite side.

->Score Tracking: Your score is displayed and updated in real-time.

# Core C++ Concepts Demonstrated
This project was built to showcase the following skills:

->Game Loop Architecture: The core while(!gameOver) loop continuously processes input, updates game logic, and redraws the screen—a fundamental pattern in game development.

->State Management: The program effectively manages numerous variables to track the game's state, including snake coordinates, tail segments, fruit location, and score.

->Standard Template Library (STL): Utilizes std::vector to dynamically manage the snake's tail as it grows in length.

->Non-Blocking User Input: Employs the <conio.h> library (_kbhit() and _getch()) to handle user input without halting the entire program, enabling smooth, real-time gameplay.

->Console Manipulation: Uses system("cls") from <cstdlib> for reliable screen clearing, allowing for animation within a standard console window.

->Algorithmic Logic: Implements the logic for snake movement, tail following, collision detection, and random fruit placement.

->Enumerations (enum): Provides a clean, readable, and type-safe way to manage the snake's direction.

# How to Compile and Run (Windows)
You will need a C++ compiler. These instructions are for the popular g++ compiler (available via MinGW or MSYS2).

Save the Files: Place SnakeGame.cpp and this README.md in the same project folder.

Open a Terminal: Open a terminal (Command Prompt or PowerShell) and navigate to your project folder using the cd command.

cd path\to\your\SnakeGameProject

Compile the Code: Run the following command to compile the source code into an executable file named snake.exe.

# g++ SnakeGame.cpp -o snake.exe

If you don't see any errors, the executable was created successfully.

Run the Game: Execute the compiled program with this command:

# .\snake.exe

Or simply snake.exe in Command Prompt.

# How to Play
W: Move Up

A: Move Left

S: Move Down

D: Move Right

X: Exit the game at any time.

The goal is to eat as much fruit (F) as possible without running into your own tail (o). Good luck!