#ifndef _PLAYER_H_
#define _PLAYER_H_
#include "Room.h"
#include "Item.h"
#include <string>
#include <memory>
#include <vector>

/**
 * @brief Represents the player character with state and capabilities.
 * 
 * The Player class manages:
 * - Player's current location in the world
 * - Inventory of collected items
 * - Player statistics (health, score)
 * - Movement and item interaction capabilities
 * 
 * The player holds a shared_ptr to their current room, allowing safe reference
 * sharing with the GameWorld that owns the rooms.
 */
class Player {
    std::string name;                        ///< Player's name
    std::shared_ptr<Room> currentRoom;       ///< Current location (shared with GameWorld)
    std::vector<Item> inventory;             ///< Items carried by the player
    int health;                              ///< Player's health points
    int score;                               ///< Player's current score

public:
    /**
     * @brief Construct a new Player with name and starting room
     * @param name_val Player's name
     * @param startingRoom Initial room location
     */
    Player(const std::string &name_val, const std::shared_ptr<Room> &startingRoom);
    
    /**
     * @brief Construct a new Player with full state
     * @param name_val Player's name
     * @param currentRoom_val Current room location
     * @param inventory_val Initial inventory items
     * @param health_val Initial health points (default: 100)
     * @param score_val Initial score (default: 0)
     */
    Player(const std::string &name_val, const std::shared_ptr<Room> &currentRoom_val, 
           const std::vector<Item> &inventory_val, int health_val = 100, int score_val = 0);
    
    /**
     * @brief Move player to a different room
     * @param next The room to move to
     */
    void moveTo(const std::shared_ptr<Room> &next);
    
    /**
     * @brief Add an item to the player's inventory
     * @param item The item to take
     */
    void takeItem(const Item &item);
    
    /**
     * @brief Remove an item from the player's inventory
     * @param item The item to drop
     */
    void dropItem(const Item &item);
    
    /**
     * @brief Display the player's inventory to console
     */
    void listInventory() const;
    
    /**
     * @brief Get the player's current inventory
     * @return Const reference to the inventory vector
     */
    const std::vector<Item> &getInventory() const;

    // Accessors for player state
    int getHealth() const;                                    ///< Get current health points
    int getScore() const;                                     ///< Get current score
    const std::string &getName() const;                      ///< Get player name
    std::shared_ptr<Room> getCurrentRoom() const;           ///< Get current room location
};
#endif // _PLAYER_H_
