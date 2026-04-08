#include "Food.h"
#include <cstdlib> // 用于 rand()

Food::Food(int width, int height) {
    Respawn(width, height);
}

void Food::Respawn(int width, int height) {
    // 生成随机食物坐标，确保不在边界上
    x = rand() % (width - 2) + 1;
    y = rand() % (height - 2) + 1;
}
