#pragma once
class Game; // 前置声明

class SaveSystem {
public:
    static void SaveGame(Game* game);
    static void LoadGame(Game* game);
};
