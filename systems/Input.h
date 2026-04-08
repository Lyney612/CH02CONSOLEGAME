#pragma once
class GameLoop; // 前置声明，防止头文件循环包含报错

class Input {
public:
    // 处理玩家的键盘输入
    static void HandleInput(GameLoop* game);
};
