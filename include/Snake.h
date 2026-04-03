#pragma once
#include <list>
#include "Point.h"

// 蛇的方向枚举
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };

class Snake {
public:
    Snake(int startX, int startY); // 构造函数：初始化蛇头位置
    
    void Move(); // 蛇的移动逻辑
    bool CheckCollision(int width, int height); // 碰撞检测
    void Grow(); // 吃食物后变长

    // Getters 获取数据
    Point GetHead() const { return {headX, headY}; }
    std::list<Point> GetBody() const { return body; }
    eDirection GetDirection() const { return dir; }
    
    // Setters 设置数据
    void SetDirection(eDirection newDir) { dir = newDir; }

    // 读档专用的数据恢复接口
    void SetHead(int x, int y) { headX = x; headY = y; }
    void SetBody(const std::list<Point>& newBody) { body = newBody; }

private:
    int headX, headY;
    eDirection dir;
    std::list<Point> body; // 链表管理蛇身
};
