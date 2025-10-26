#include "Player.h"
#include <iostream>
#include <algorithm>

Player::Player(const std::string &name_val, const std::shared_ptr<Room> &startingRoom)
    : name{name_val}, currentRoom{startingRoom}, health{100}, score{0} {
}   

Player::Player(const std::string &name_val, const std::shared_ptr<Room> &currentRoom_val, const std::vector<Item> &inventory_val, int health_val, int score_val)
    : name{name_val}, currentRoom{currentRoom_val}, inventory{inventory_val}, health{health_val}, score{score_val} {
}

void Player::moveTo(const std::shared_ptr<Room> &next) {
    currentRoom = next;
}

void Player::takeItem(const Item &item) {
    inventory.push_back(item);
}

void Player::dropItem(const Item &item) {
    auto item_pos = std::find(inventory.begin(),inventory.end(), item);
    if (item_pos != inventory.end()){
        inventory.erase(item_pos);
        std::cout << "Dropped " << item.getName() << std::endl;
    } else {
        std::cout << "Item not found in inventory" << std::endl;
    }
    
}

void Player::listInventory() const {
    size_t item_counter {};
    std::cout << "\n== Inventory ==================================" << std::endl;
    if (inventory.empty()) {
        std::cout << "Your inventory is empty" << std::endl;
    } else {
        for (const auto &item:inventory){
            std::cout << ++item_counter << ". " << item.getName() << std::endl;
        }
        std::cout << "That's all you have!" << std::endl;
    }
    std::cout << "==================================================" << std::endl;
    
    std::cout << std::endl;
}

const std::vector<Item>& Player::getInventory() const {
    return inventory;
}

int Player::getHealth() const {
    return health;
}

int Player::getScore() const {
    return score;
}

const std::string &Player::getName() const {
    return name;
}

std::shared_ptr<Room> Player::getCurrentRoom() const {
    return currentRoom;
}
