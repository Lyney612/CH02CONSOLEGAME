#include "StateMachine.h"

StateMachine::StateMachine() {
    // 游戏一启动，默认进入菜单状态
    currentState = GameState::MENU; 
}

GameState StateMachine::GetState() const {
    return currentState;
}

void StateMachine::ChangeState(GameState newState) {
    currentState = newState;
}
