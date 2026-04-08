#include "Input.h"
#include "GameLoop.h"
#include "SaveSystem.h"
#include <conio.h>

void Input::HandleInput(GameLoop* game) {
    if (_kbhit()) {
        char currentKey = _getch();
        
        StateMachine* fsm = game->GetFSM();
        GameState currentState = fsm->GetState();
        // 无论什么状态，按下 X 直接退出游戏
        if (currentKey == 'x' || currentKey == 'X') {
            fsm->ChangeState(GameState::EXIT);
            return;
        }
        // ================= 状态机权限分离 =================
        // 1. 在 MENU (菜单) 状态下
        if (currentState == GameState::MENU) {
            if (currentKey == '\r') { // 按下回车键开始游戏
                fsm->ChangeState(GameState::RUNNING);
            }
            if (currentKey == 'l' || currentKey == 'L') {
                SaveSystem::LoadGame(game); // 允许在菜单读档
                fsm->ChangeState(GameState::RUNNING); // 读档后直接开跑
            }
            return; // 拦截其他输入
        }
        // 2. 在 GAME_OVER (死亡结算) 状态下
        if (currentState == GameState::GAME_OVER) {
            if (currentKey == '\r') { // 按下回车键退回到菜单 (需重启数据，暂略)
                fsm->ChangeState(GameState::EXIT); // 暂时直接退出
            }
            return;
        }
        // 3. 全局暂停控制 (只有在 RUNNING 或 PAUSED 状态下有效)
        if (currentKey == 'p' || currentKey == 'P') {
            if (currentState == GameState::RUNNING) {
                fsm->ChangeState(GameState::PAUSED);
            } else if (currentState == GameState::PAUSED) {
                fsm->ChangeState(GameState::RUNNING);
                game->SetStatusMessage(""); 
            }
            return;
        }
        // 4. 存档系统 (只有在暂停时允许)
        if (currentState == GameState::PAUSED) {
            if (currentKey == 'k' || currentKey == 'K') {
                SaveSystem::SaveGame(game); 
            }
            return; // 暂停状态拦截方向输入
        }
        // 5. 只有在 RUNNING 状态下，才处理方向键
        if (currentState == GameState::RUNNING) {
            Snake* snake = game->GetSnake();

            switch (currentKey) {
                case 'a': case 'A': snake->SetNextDirection(LEFT); break;
                case 'd': case 'D': snake->SetNextDirection(RIGHT); break;
                case 'w': case 'W': snake->SetNextDirection(UP); break;
                case 's': case 'S': snake->SetNextDirection(DOWN); break;
            }
        }
    }
}
