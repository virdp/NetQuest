#ifndef _PLAYER_H_
#define _PLAYER_H_
#include "Room.h"
#include "Item.h"
#include <string>
#include <memory>
#include <vector>

class Player {
    std::string name;
    std::shared_ptr<Room> currentRoom;
    std::vector<Item> inventory;
    int health;
    int score;

public:
    Player(const std::string &name_val, const std::shared_ptr<Room> &startingRoom);
    Player(const std::string &name_val, const std::shared_ptr<Room> &currentRoom_val, const std::vector<Item> &inventory_val, int health_val = 100, int score_val = 0);
    void moveTo(const std::shared_ptr<Room> &next);
    void takeItem(const Item &item);
    void dropItem(const Item &item);
    void listInventory() const;
    const std::vector<Item> &getInventory() const;

    int getHealth() const;
    int getScore() const;
    const std::string &getName() const;
    std::shared_ptr<Room> getCurrentRoom() const;
};
#endif // _PLAYER_H_
