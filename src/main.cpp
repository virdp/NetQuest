#include "Game.h"
#include <iostream>

int main() {
    std::string playerName;
    std::cout << "Enter your name: ";
    std::getline(std::cin, playerName);
    
    Game game(playerName);
    game.run();
    
    return 0;
}
