#pragma once
#include <string>
#include "Snake.h"
#include "Food.h"

class Renderer {
public:
    // 初始化控制台属性
    static void InitConsole();
    
    // 绘制一帧游戏画面
    static void Draw(int width, int height, const Snake& snake, const Food& food, int score, bool isPaused, const std::string& msg);
    static void DrawEndScreen(bool isWin); 
};
