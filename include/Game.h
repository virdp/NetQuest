#ifndef _GAME_H_
#define _GAME_H_
#include "GameWorld.h"
#include "CommandParser.h"

/**
 * @brief Main game controller class responsible for the game loop and user interaction.
 * 
 * The Game class acts as the central coordinator, handling:
 * - Main game loop and user input processing
 * - Command parsing and dispatch to appropriate handlers
 * - User interface (input/output) management
 * - Game initialization and world setup
 * 
 * This class is designed to be the primary interface between the user and the game world,
 * making it easy to replace input sources (console -> network) in the future.
 */
class Game {
    GameWorld world;    ///< The game world containing all rooms, items, and the player
    bool running;       ///< Flag to control the main game loop
    
public:
    /**
     * @brief Construct a new Game with a player name
     * @param playerName The name of the player character
     */
    Game(const std::string& playerName);
    
    /**
     * @brief Run the main game loop until the player quits
     */
    void run();
    
    /**
     * @brief Process a single command from user input
     * @param input Raw command string from the user
     */
    void processCommand(const std::string& input);
    
    /**
     * @brief Initialize the game world with rooms, items, and connections
     */
    void initializeWorld();
    
private:
    // Command handlers - these methods handle specific game actions
    void takeItem(const std::string& itemName);      ///< Handle taking items from rooms
    void dropItem(const std::string& itemName);      ///< Handle dropping items from inventory  
    void examineItem(const std::string& itemName);   ///< Handle examining items in detail
    void lookAround();                                ///< Handle listing items in current room
    void showHelp();                                  ///< Display available commands to user
};
#endif // _GAME_H_
