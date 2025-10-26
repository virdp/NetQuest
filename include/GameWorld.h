#ifndef _GAME_WORLD_H_
#define _GAME_WORLD_H_
#include "Player.h"
#include "Room.h"
#include <memory>
#include <unordered_map>
#include <string>

/**
 * @brief Central manager for the game world state and player.
 * 
 * GameWorld is responsible for:
 * - Managing all rooms in the game world
 * - Handling room creation and linking
 * - Managing player movement between rooms
 * - Providing access to world state for other systems
 * 
 * This class owns all game objects and serves as the authoritative source
 * for world state, making it ideal for future save/load functionality.
 */
class GameWorld {
    std::unordered_map<std::string, std::shared_ptr<Room>> rooms;  ///< All rooms in the world, indexed by name
    Player player;                                                 ///< The player character
    
public:
    /**
     * @brief Construct a new GameWorld with a named player
     * @param player_name Name of the player character
     */
    GameWorld(const std::string &player_name);
    
    /**
     * @brief Create a new room in the world
     * @param name Unique identifier for the room
     * @param description Descriptive text for the room
     * @return true if room was created successfully, false if name already exists
     */
    bool createRoom(const std::string &name, const std::string &description);
    
    /**
     * @brief Get a room by name
     * @param name The room identifier
     * @return Shared pointer to the room, or nullptr if not found
     */
    std::shared_ptr<Room> getRoom(const std::string& name);
    
    /**
     * @brief Link two rooms with bidirectional exits
     * @param room1_name First room identifier
     * @param room2_name Second room identifier  
     * @param direction1 Direction from room1 to room2
     * @return true if linking was successful, false if either room doesn't exist
     */
    bool linkRooms(const std::string &room1_name, const std::string &room2_name, 
                   const std::string &direction1);
    
    /**
     * @brief Move the player in a specified direction
     * @param direction Direction string (e.g., "north", "south")
     * @return true if movement was successful, false if invalid direction or no exit
     */
    bool movePlayer(const std::string &direction);
    
    /**
     * @brief Move the player using Direction enum
     * @param direction Direction enum value
     * @return true if movement was successful, false if invalid direction or no exit
     */
    bool movePlayer(Direction direction);
    
    /**
     * @brief Display description of the player's current room
     */
    void describeCurrentRoom() const;
    
    /**
     * @brief Get reference to the player (mutable)
     * @return Reference to the player object
     */
    Player &getPlayer();
    
    /**
     * @brief Get const reference to the player (immutable)
     * @return Const reference to the player object
     */
    const Player &getPlayer() const;
    
    /**
     * @brief Set the player's starting room
     * @param roomName Name of the room to place the player in
     */
    void setPlayerStartRoom(const std::string& roomName);
};
#endif
