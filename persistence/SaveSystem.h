#pragma once
class GameLoop; // 前置声明

class SaveSystem {
public:
    static void SaveGame(GameLoop* game);
    static void LoadGame(GameLoop* game);
};
