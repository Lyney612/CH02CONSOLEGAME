#pragma once
#include "Point.h"

class Food {
public:
    Food(int width, int height); // 构造函数：生成食物
    void Respawn(int width, int height); // 被吃掉后重新生成
    
    Point GetPosition() const { return {x, y}; }
    
    // 读档专用接口
    void SetPosition(int newX, int newY) { x = newX; y = newY; }

private:
    int x, y;
};
