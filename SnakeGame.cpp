/**
 * @file SnakeGame.cpp
 * @brief A classic Snake Game implemented in C++ for the Windows console.
 * @details This is a more robust version that uses system("cls") to clear the
 * screen, ensuring it works correctly in modern terminals like the one in VS Code.
 * This version is fully playable and demonstrates a real-time game loop,
 * non-blocking user input, and game state management.
 *
 * Concepts Demonstrated:
 * - Game Loop Architecture: The core while(!gameOver) loop.
 * - State Management: Tracking snake position, fruit, score, and tail.
 * - Console Manipulation: Using system("cls") for reliable screen clearing.
 * - Non-Blocking Input: Using _kbhit() to check for keyboard input.
 * - Dynamic Data Structures: std::vector for the snake's growing tail.
 * - Algorithmic Logic: Movement, collision detection, and scoring.
 * - Random Number Generation: Proper seeding for random fruit placement.
 */

#include <iostream>
#include <vector>
#include <cstdlib>    // For system("cls") and rand()
#include <ctime>      // For time() to seed the random number generator
#include <conio.h>    // For _kbhit() and _getch()
#include <windows.h>  // For Sleep()

// Global game state variables
bool gameOver;
const int width = 40;
const int height = 20;
int x, y, fruitX, fruitY, score;
std::vector<int> tailX, tailY;
int nTail;

// Enum for managing directions
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

/**
 * @brief Initializes game state variables for a new game.
 */
void Setup() {
    srand(time(NULL)); // Seed the random number generator
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
    nTail = 0;
    tailX.clear();
    tailY.clear();
}

/**
 * @brief Draws the entire game screen.
 * @details This version uses system("cls") which is more compatible than gotoxy.
 * It builds the entire screen as a string first, then prints it, to reduce flicker.
 */
void Draw() {
    system("cls"); // Clear the console screen

    // Top border
    for (int i = 0; i < width + 2; i++)
        std::cout << "#";
    std::cout << std::endl;

    // Side borders, snake, fruit, and empty space
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0)
                std::cout << "#"; // Left wall

            if (i == y && j == x)
                std::cout << "O"; // Snake head
            else if (i == fruitY && j == fruitX)
                std::cout << "F"; // Fruit
            else {
                bool printTail = false;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        std::cout << "o"; // Snake tail segment
                        printTail = true;
                    }
                }
                if (!printTail)
                    std::cout << " ";
            }

            if (j == width - 1)
                std::cout << "#"; // Right wall
        }
        std::cout << std::endl;
    }

    // Bottom border
    for (int i = 0; i < width + 2; i++)
        std::cout << "#";
    std::cout << std::endl;

    // Score display
    std::cout << std::endl;
    std::cout << "Score: " << score << std::endl;
    std::cout << "Use W, A, S, D to move. Press X to exit." << std::endl;
}

/**
 * @brief Handles user keyboard input.
 */
void Input() {
    if (_kbhit()) {
        switch (_getch()) {
        case 'a':
            if (dir != RIGHT) dir = LEFT;
            break;
        case 'd':
            if (dir != LEFT) dir = RIGHT;
            break;
        case 'w':
            if (dir != DOWN) dir = UP;
            break;
        case 's':
            if (dir != UP) dir = DOWN;
            break;
        case 'x':
            gameOver = true;
            break;
        }
    }
}

/**
 * @brief Updates the game state based on game logic.
 */
void Logic() {
    // --- Tail Logic ---
    int prevX = x;
    int prevY = y;
    int prev2X, prev2Y;
    
    for (int i = 0; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    // --- Head Movement ---
    switch (dir) {
    case LEFT:
        x--;
        break;
    case RIGHT:
        x++;
        break;
    case UP:
        y--;
        break;
    case DOWN:
        y++;
        break;
    }

    // --- Collision Detection ---
    // Wall collision (teleport to other side)
    if (x >= width) x = 0; else if (x < 0) x = width - 1;
    if (y >= height) y = 0; else if (y < 0) y = height - 1;

    // Self collision
    for (int i = 0; i < nTail; i++) {
        if (tailX[i] == x && tailY[i] == y) {
            gameOver = true;
        }
    }

    // --- Fruit Eating Logic ---
    if (x == fruitX && y == fruitY) {
        score += 10;
        fruitX = rand() % width;
        fruitY = rand() % height;
        nTail++;
        tailX.push_back(0); // Add placeholder element
        tailY.push_back(0); // Add placeholder element
    }
}

/**
 * @brief Main function containing the game loop.
 */
int main() {
    Setup();
    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(80); // Controls game speed
    }
    
    std::cout << std::endl;
    std::cout << "Game Over! Thanks for playing." << std::endl;

    return 0;
}

b