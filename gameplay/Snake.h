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
    eDirection GetDirection() const { return currentDir; }
    void SetNextDirection(eDirection newDir);

    // 读档专用的数据恢复接口
    void SetHead(int x, int y) { headX = x; headY = y; }
    void SetBody(const std::list<Point>& newBody) { body = newBody; }

    void ForceSetDirection(eDirection dir) { currentDir = dir; nextDir = dir; }
private:
    // 用于判断两个方向是否严格相反（180度）
    bool IsOpposite(eDirection d1, eDirection d2) const;

private:
    int headX, headY;

    eDirection currentDir; // 当前蛇实际正在移动的方向
    eDirection nextDir;    // 玩家输入的预期下一个方向
    
    std::list<Point> body; // 链表管理蛇身
};
