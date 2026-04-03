#include "Game.h"
#include "Renderer.h"
#include <ctime>
#include <cstdlib>
    

int main() {
    srand((unsigned)time(0)); // 初始化随机数种子
    Renderer::InitConsole();  // 初始化控制台

    Game game; // 实例化游戏
    game.Run(); // 启动游戏循环

    return 0;
}
