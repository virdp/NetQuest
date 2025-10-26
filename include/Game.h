#ifndef _GAME_H_
#define _GAME_H_
#include "GameWorld.h"
#include "CommandParser.h"

class Game {
    GameWorld world;
    bool running;
    
public:
    Game(const std::string& playerName);
    void run();
    void processCommand(const std::string& input);
    void initializeWorld();
    
private:
    void takeItem(const std::string& itemName);
    void dropItem(const std::string& itemName);
    void examineItem(const std::string& itemName);
    void lookAround();
    void showHelp();
};
#endif // _GAME_H_
