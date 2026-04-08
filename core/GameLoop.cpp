#include "GameLoop.h"
#include "Renderer.h"
#include "Input.h"
#include <windows.h>
#include <conio.h>
#include <iostream>

using namespace std;

GameLoop::GameLoop() {
    score = 0;
    statusMessage = "";

    // 实例化蛇和食物
    snake = new Snake(width / 2, height / 2);
    food = new Food(width, height);
}

GameLoop::~GameLoop() {
    delete snake;
    delete food;
}

void GameLoop::Run() {
    while (fsm.GetState() != GameState::EXIT) {// 只要状态不是 EXIT，就一直运行
        // 1. 获取当前的高精度时间
        timeSystem.Update();
        // 2. 以极高的频率（不受蛇速度限制）侦测玩家按键，实现零延迟输入
        Input::HandleInput(this);
        // 3. 【核心改造】：只有当时间累积达到 tickInterval 时，蛇才走一步
        if (timeSystem.ShouldTickLogic()) {
            Logic();
            timeSystem.ConsumeTick(); // 执行完逻辑，扣除时间
        }
        // 4. 每一帧都绘制画面（即使蛇不动了，输入和 UI 也要及时更新）
        Renderer::Draw(width, height, *snake, *food, score, fsm.GetState(), statusMessage);
        
        Sleep(10);  // 10ms 的帧间隔，控制 CPU 占用率
    }

}

void GameLoop::Logic() {
    if (fsm.GetState() != GameState::RUNNING) return; 
    snake->Move(); // 移动

    // 碰撞检测
    if (snake->CheckCollision(width, height)) {
        fsm.ChangeState(GameState::GAME_OVER); // 撞墙进入死亡状态
        return;
    }

    // 吃食物检测
    if (snake->GetHead().x == food->GetPosition().x && snake->GetHead().y == food->GetPosition().y) {
        score += 10;
        snake->Grow();
        food->Respawn(width, height);
        timeSystem.UpdateSpeed(score); // 根据分数动态调整速度
        
        if (score >= 100) {
            fsm.ChangeState(GameState::GAME_OVER); // 胜利也进入结算状态
        }
    }
}
