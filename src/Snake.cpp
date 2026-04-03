#include "Snake.h"

Snake::Snake(int startX, int startY) {
    headX = startX;
    headY = startY;
    dir = STOP;
}

void Snake::Move() {
    if (dir == STOP) return;

    // 1. 把当前头的位置压入身体
    body.push_front({headX, headY});

    // 2. 更新头的位置
    switch (dir) {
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
