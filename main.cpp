#include "GameLoop.h"
#include "Renderer.h"
#include <ctime>
#include <cstdlib>
    

int main() {
    srand((unsigned)time(0)); // 初始化随机数种子
    Renderer::InitConsole();  // 初始化控制台

    GameLoop GameLoop; // 实例化游戏
    GameLoop.Run(); // 启动游戏循环

    return 0;
}
