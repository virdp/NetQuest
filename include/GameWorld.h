#ifndef _GAME_WORLD_H_
#define _GAME_WORLD_H_
#include "Player.h"
#include "Room.h"
#include <memory>
#include <unordered_map>
#include <string>

class GameWorld {
    std::unordered_map<std::string, std::shared_ptr<Room>> rooms;
    Player player;
public:
    GameWorld(const std::string &player_name);
    bool createRoom(const std::string &name, const std::string &description);
    std::shared_ptr<Room> getRoom(const std::string& name);
    bool linkRooms(const std::string &room1_name, const std::string &room2_name, 
                   const std::string &direction1);
    bool movePlayer(const std::string &direction);
    bool movePlayer(Direction direction);
    void describeCurrentRoom() const;
    Player &getPlayer();
    const Player &getPlayer() const;
    void setPlayerStartRoom(const std::string& roomName);
};
#endif
