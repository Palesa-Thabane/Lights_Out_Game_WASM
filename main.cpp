#include "raylib.h"
#include <vector>
#include <random>
#include <algorithm>

const int GRID_SIZE = 5;
const int CELL_SIZE = 80;
const int MARGIN = 10;
const int WINDOW_SIZE = GRID_SIZE * CELL_SIZE + 2 * MARGIN;

class LightsOut {
private:
    std::vector<std::vector<bool>> grid;
    bool gameWon;
    
    void toggleLight(int row, int col) {
        if (row >= 0 && row < GRID_SIZE && col >= 0 && col < GRID_SIZE) {
            grid[row][col] = !grid[row][col];
        }
    }
    
    void checkWin() {
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (grid[i][j]) return;
            }
        }
        gameWon = true;
    }
    
public:
    LightsOut() : gameWon(false) {
        grid.resize(GRID_SIZE, std::vector<bool>(GRID_SIZE, false));
        
        // Initialize grid with random lights
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, 1);
        
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                grid[i][j] = dis(gen);
            }
        }
    }
    
    void handleClick(Vector2 mousePos) {
        if (gameWon) return;
        
        // Check if reset button was clicked
        Rectangle resetButton = {(float)WINDOW_SIZE/2 - 100.0f, (float)WINDOW_SIZE + 80.0f, 200.0f, 40.0f};
        if (CheckCollisionPointRec(mousePos, resetButton)) {
            resetGame();
            return;
        }
        
        // Check grid bounds
        if (mousePos.x < MARGIN || mousePos.y < MARGIN + 80 || 
            mousePos.x >= MARGIN + GRID_SIZE * CELL_SIZE || 
            mousePos.y >= MARGIN + GRID_SIZE * CELL_SIZE + 80) {
            return;
        }
        
        // Calculate grid position
        int col = (int)((mousePos.x - MARGIN) / CELL_SIZE);
        int row = (int)((mousePos.y - MARGIN - 80) / CELL_SIZE);
        
        // Toggle the clicked light and its neighbors
        toggleLight(row, col);
        toggleLight(row - 1, col);
        toggleLight(row + 1, col);
        toggleLight(row, col - 1);
        toggleLight(row, col + 1);
        
        checkWin();
    }
    
    void resetGame() {
        gameWon = false;
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, 1);
        
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                grid[i][j] = dis(gen);
            }
        }
    }
    
    void draw() {
        ClearBackground((Color){30, 30, 60, 255});
        
        // Draw title
        DrawText("Lights Out", WINDOW_SIZE/2 - MeasureText("Lights Out", 40)/2, 10, 40, WHITE);
        
        // Draw instructions
        const char* instructions = "Click on a light to toggle it and its neighbors";
        DrawText(instructions, WINDOW_SIZE/2 - MeasureText(instructions, 20)/2, 60, 20, WHITE);
        
        // Draw cells
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                Rectangle cell = {
                    (float)(MARGIN + j * CELL_SIZE + 1),
                    (float)(MARGIN + i * CELL_SIZE + 1 + 80),
                    (float)(CELL_SIZE - 2),
                    (float)(CELL_SIZE - 2)
                };
                
                if (grid[i][j]) {
                    DrawRectangleRec(cell, (Color){255, 255, 150, 255}); // Light on (yellow)
                } else {
                    DrawRectangleRec(cell, (Color){50, 50, 100, 255}); // Light off (dark blue)
                }
                
                DrawRectangleLinesEx(cell, 1, (Color){100, 100, 100, 255});
            }
        }
        
        // Draw reset button
        DrawRectangle(WINDOW_SIZE/2 - 100, WINDOW_SIZE + 80, 200, 40, GREEN);
        DrawText("Reset Game", WINDOW_SIZE/2 - MeasureText("Reset Game", 24)/2, WINDOW_SIZE + 88, 24, BLACK);
        
        // Draw win message if game is won
        if (gameWon) {
            const char* winText = "You Win! Click reset to play again.";
            DrawText(winText, WINDOW_SIZE/2 - MeasureText(winText, 30)/2, WINDOW_SIZE + 30, 30, YELLOW);
        }
    }
};

int main() {
    InitWindow(WINDOW_SIZE, WINDOW_SIZE + 120, "Lights Out");
    SetTargetFPS(60);
    
    LightsOut game;
    
    while (!WindowShouldClose()) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            game.handleClick(GetMousePosition());
        }
        
        BeginDrawing();
        game.draw();
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}