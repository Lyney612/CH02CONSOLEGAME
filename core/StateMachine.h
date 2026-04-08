#pragma once

// 5 种核心状态
enum class GameState {
    MENU,       // 游戏启动时的菜单界面
    RUNNING,    // 正常游玩中
    PAUSED,     // 暂停状态
    GAME_OVER,  // 死亡结算界面
    EXIT        // 退出游戏程序
};

class StateMachine {
public:
    StateMachine();
    
    GameState GetState() const;
    void ChangeState(GameState newState);

private:
    GameState currentState;
};
