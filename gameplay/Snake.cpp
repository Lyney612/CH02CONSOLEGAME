#include "Snake.h"

Snake::Snake(int startX, int startY) {
    headX = startX;
    headY = startY;
    currentDir = STOP;
    nextDir = STOP;
}

// 实现方向对立的判断
bool Snake::IsOpposite(eDirection d1, eDirection d2) const {
    if (d1 == LEFT && d2 == RIGHT) return true;
    if (d1 == RIGHT && d2 == LEFT) return true;
    if (d1 == UP && d2 == DOWN) return true;
    if (d1 == DOWN && d2 == UP) return true;
    return false;
}
// 【核心】：过滤不合法的输入
void Snake::SetNextDirection(eDirection newDir) {
    // 策略：如果新输入的指令与“蛇当前物理朝向”相反，则忽略。
    // 如果不相反，则更新 nextDir，保留这帧里最新一次合法的按键。
    if (!IsOpposite(newDir, currentDir)) {
        nextDir = newDir;
    }
}

void Snake::Move() {
    if (nextDir == STOP) return;
    currentDir = nextDir; // 只有在 Move() 时才真正更新当前方向，确保一帧内多次输入只算最后一次

    // 1. 把当前头的位置压入身体
    body.push_front({headX, headY});

    // 2. 更新头的位置
    switch (currentDir) {
        case LEFT:  headX--; break;
        case RIGHT: headX++; break;
        case UP:    headY--; break;
        case DOWN:  headY++; break;
        case STOP:  break;
    }

    // 3. 每次移动默认删掉尾巴（保持长度不变）
    body.pop_back(); 
}

void Snake::Grow() {
    // 吃食物后，在尾部增加一节（把刚删掉的尾巴补回来）
    if (!body.empty()) {
        body.push_back(body.back());
    } else {
        body.push_back({headX, headY});
    }
}

bool Snake::CheckCollision(int width, int height) {
    // 撞墙检测
    if (headX <= 0 || headX >= width - 1 || headY < 0 || headY >= height)
        return true;

    // 咬自己检测
    for (auto bodyPart : body) {
        if (bodyPart.x == headX && bodyPart.y == headY)
            return true;
    }
    return false;
}
