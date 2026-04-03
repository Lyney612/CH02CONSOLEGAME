#include "Game.h"
#include "Renderer.h"
#include "Input.h"
#include <windows.h>
#include <conio.h>
#include <iostream>

using namespace std;

Game::Game() {
    isGameOver = false;
    isPaused = false;
    score = 0;
    statusMessage = "";

    // 实例化蛇和食物
    snake = new Snake(width / 2, height / 2);
    food = new Food(width, height);
}

Game::~Game() {
    delete snake;
    delete food;
}

void Game::Run() {
    while (!isGameOver) {
        Renderer::Draw(width, height, *snake, *food, score, isPaused, statusMessage);
        Input::HandleInput(this);
        Logic();
        Sleep(100); 
    }

    // 游戏结束，补画最后一帧并清空输入
    Renderer::Draw(width, height, *snake, *food, score, isPaused, statusMessage);
    
    COORD coord = {0, (SHORT)(height + 3)};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    Renderer::DrawEndScreen(score >= 100);

    while (_kbhit()) _getch(); // 清空多余按键
    cout << "\nPress any key to exit...\n";

    _getch(); // 等待玩家确认后退出
}

void Game::Logic() {
    if (isPaused || snake->GetDirection() == STOP) return; 

    snake->Move(); // 移动

    // 碰撞检测
    if (snake->CheckCollision(width, height)) {
        isGameOver = true;
        return;
    }

    // 吃食物检测
    if (snake->GetHead().x == food->GetPosition().x && snake->GetHead().y == food->GetPosition().y) {
        score += 10;
        snake->Grow();
        food->Respawn(width, height);
        
        if (score >= 100) {
            isGameOver = true;
        }
    }
}
