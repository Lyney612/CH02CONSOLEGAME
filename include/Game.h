#pragma once
#include <string>
#include "Snake.h"
#include "Food.h"

class Game {
public:
    Game();
    ~Game(); // 析构函数：释放内存
    void Run(); // 游戏主循环

    // 状态管理接口
    void TogglePause() { isPaused = !isPaused; }
    bool IsPaused() const { return isPaused; }
    void SetGameOver(bool state) { isGameOver = state; }
    bool IsGameOver() const { return isGameOver; }

    int GetScore() const { return score; }
    void AddScore(int s) { score += s; }
    void SetScore(int s) { score = s; }

    void SetStatusMessage(const std::string& msg) { statusMessage = msg; }

    int GetWidth() const { return width; }
    int GetHeight() const { return height; }

    // 供外部获取蛇和食物的指针
    Snake* GetSnake() { return snake; }
    Food* GetFood() { return food; }

private:
    void Logic(); // 每一帧的逻辑更新

private:
    Snake* snake;
    Food* food;
    
    bool isGameOver;
    bool isPaused;
    int score;
    std::string statusMessage;
    
    const int width = 20;
    const int height = 20;
};
