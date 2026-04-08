#include "SaveSystem.h"
#include "GameLoop.h"
#include <fstream>
#include <sstream>

void SaveSystem::SaveGame(GameLoop* game) {
    std::ofstream outFile("save.txt");
    if (!outFile.is_open()) return;

    outFile << "score=" << game->GetScore() << "\n";
    outFile << "dir=" << (int)game->GetSnake()->GetDirection() << "\n";
    outFile << "head=" << game->GetSnake()->GetHead().x << "," << game->GetSnake()->GetHead().y << "\n";
    outFile << "food=" << game->GetFood()->GetPosition().x << "," << game->GetFood()->GetPosition().y << "\n";
    
    outFile << "snake=";
    for (auto bodyPart : game->GetSnake()->GetBody()) {
        outFile << bodyPart.x << "," << bodyPart.y << ";";
    }
    outFile << "\n";

    outFile.close();
    game->SetStatusMessage("Game Saved Successfully!");
}

void SaveSystem::LoadGame(GameLoop* game) {
    std::ifstream inFile("save.txt");
    if (!inFile.is_open()) return;

    std::string line;
    std::list<Point> newBody;

    while (getline(inFile, line)) {
        if (line.find("score=") == 0) game->SetScore(std::stoi(line.substr(6))); // 恢复分数
        else if (line.find("dir=") == 0) game->GetSnake()->ForceSetDirection((eDirection)std::stoi(line.substr(4))); // 恢复方向
        else if (line.find("head=") == 0) {
            int commaPos = line.find(",");
            game->GetSnake()->SetHead(std::stoi(line.substr(5, commaPos - 5)), std::stoi(line.substr(commaPos + 1)));
        } 
        else if (line.find("food=") == 0) {
            int commaPos = line.find(",");
            game->GetFood()->SetPosition(std::stoi(line.substr(5, commaPos - 5)), std::stoi(line.substr(commaPos + 1)));
        } 
        else if (line.find("snake=") == 0) {
            std::string data = line.substr(6);
            std::stringstream ss(data);
            std::string pair;
            while (getline(ss, pair, ';')) {
                if (pair.empty()) continue;
                int commaPos = pair.find(',');
                newBody.push_back({std::stoi(pair.substr(0, commaPos)), std::stoi(pair.substr(commaPos + 1))});
            }
            game->GetSnake()->SetBody(newBody);
        }
    }
    inFile.close();
    game->SetStatusMessage("Game Loaded Successfully!");
}
