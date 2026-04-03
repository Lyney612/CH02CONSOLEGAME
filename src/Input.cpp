#include "Input.h"
#include "Game.h"
#include "SaveSystem.h"
#include <conio.h>

void Input::HandleInput(Game* game) {
    if (_kbhit()) {
        char currentKey = _getch(); 
        
        if (currentKey == 'p' || currentKey == 'P') {
            game->TogglePause();
            game->SetStatusMessage(""); 
            return;
        }
        if (currentKey == 'k' || currentKey == 'K') {
            if (game->IsPaused()) SaveSystem::SaveGame(game); 
            return;
        }
        if (currentKey == 'l' || currentKey == 'L') {
            if (game->IsPaused()) SaveSystem::LoadGame(game); 
            return;
        }
        if (currentKey == 'x' || currentKey == 'X') {
            game->SetGameOver(true); 
            return;
        }

        if (game->IsPaused()) return;

        Snake* snake = game->GetSnake();
        eDirection dir = snake->GetDirection();

        switch (currentKey) {
            case 'a': case 'A': if (dir != RIGHT) snake->SetDirection(LEFT); break;
            case 'd': case 'D': if (dir != LEFT) snake->SetDirection(RIGHT); break;
            case 'w': case 'W': if (dir != DOWN) snake->SetDirection(UP); break;
            case 's': case 'S': if (dir != UP) snake->SetDirection(DOWN); break;
        }
    }
}
