#include "Renderer.h"
#include <iostream>
#include <windows.h>

void Renderer::InitConsole() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursor_info = {1, 0}; 
    SetConsoleCursorInfo(hOut, &cursor_info);
    
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}

void Renderer::Draw(int width, int height, const Snake& snake, const Food& food, int score, GameState state, const std::string& msg) {
    COORD coord = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);

    std::string buffer = "";
    Point head = snake.GetHead();
    Point fPos = food.GetPosition();
    std::list<Point> body = snake.GetBody();

    for (int i = 0; i < width; i++) buffer += "\033[93m#\033[0m";
    buffer += "\n";

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0 || j == width - 1) {
                buffer += "\033[93m#\033[0m";
            }
            else if (j == head.x && i == head.y) {   
                buffer += "\033[92mO\033[0m"; 
            }
            else if (j == fPos.x && i == fPos.y) {
                buffer += "\033[91mF\033[0m"; 
            }
            else {
                bool isBody = false;
                for (auto bodyPart : body) {
                    if (bodyPart.x == j && bodyPart.y == i) {
                        isBody = true; break;
                    }
                }
                if (isBody) buffer += "\033[32mo\033[0m";
                else buffer += " "; 
            }
        }
        buffer += "\n";
    }

    for (int i = 0; i < width; i++) buffer += "\033[93m#\033[0m";
    buffer += "\n";
    
    buffer += "Score: " + std::to_string(score) + " (GET 100 POINTS TO CLAIM VICTORY)\n";
    buffer += "Controls: [W/A/S/D] Move  [P] Pause  [K] Save  [L] Load  [X] Exit\n";
    
     // 根据不同的状态，显示不同的 UI 横幅
    if (state == GameState::MENU) {
        buffer += "\033[96m >>> PRESS [ENTER] TO START OR [L] TO LOAD <<< \033[0m\n";
    }
    else if (state == GameState::PAUSED) {
        buffer += "\033[93m >>> GAME PAUSED <<< \033[0m\n";
        if (msg != "") buffer += "\033[96m [" + msg + "] \033[0m\n"; 
    }
    else if (state == GameState::GAME_OVER) {
        if (score >= 100) {
            buffer += "\033[93m====================================\033[0m\n";
            buffer += "\033[92m      Congratulations! You Win!     \033[0m\n";
            buffer += "\033[93m====================================\033[0m\n";
        } else {
            buffer += "\033[93m====================================\033[0m\n";
            buffer += "\033[91m        Game Over! Try Again.       \033[0m\n";
            buffer += "\033[93m====================================\033[0m\n";
        }
        buffer += "\nPress [ENTER] or [X] to exit...\n";
    }

    std::cout << buffer; 
}


