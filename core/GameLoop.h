#pragma once
#include <string>
#include "Snake.h"
#include "Food.h"
#include "StateMachine.h" // 引入状态机
#include "TimeSystem.h" // 引入时间系统

class GameLoop {
public:
    GameLoop();
    ~GameLoop(); // 析构函数：释放内存
    void Run(); // 游戏主循环

    // 获取状态机的指针，供外部(Input模块)使用
    StateMachine* GetFSM() { return &fsm; }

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
    StateMachine fsm; //` 游戏状态机
    TimeSystem timeSystem; // 游戏时间系统

    int score;
    std::string statusMessage;
    
    const int width = 20;
    const int height = 20;
};
