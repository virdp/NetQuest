#include "Room.h"
#include <iostream>
#include <algorithm>

Room::Room(const std::string &name_val, const std::string &description_val, const std::vector<Item> &items_val, const std::unordered_map<std::string, std::shared_ptr<Room>> &exits_val)
    : name{name_val}, description{description_val}, items{items_val}, exits{exits_val}, visited{false} {
}

Room::Room(const std::string &name_val, const std::string &description_val)
    : Room{name_val, description_val, {}, {}} {
}

Room::Room(const std::string &name_val, const std::string &description_val, const std::vector<Item> &items_val)
    : Room{name_val, description_val, items_val, {}} {
}

bool Room::setExit(const std::string &direction, const std::shared_ptr<Room> &target_room) {
    return exits.insert(std::make_pair(direction, target_room)).second;
}

bool Room::removeExit(const std::string &direction) {
    return (exits.erase(direction) > 0);
}

std::shared_ptr<Room> Room::getExit(const std::string& direction) const {
    auto result_pos = exits.find(direction);
    if (result_pos != exits.end())
        return result_pos->second;
    return nullptr;
}

bool Room::addItem(const Item &item) {
    auto item_pos = std::find(items.begin(), items.end(), item);
    if (item_pos != items.end()) 
        return false;
     else {
         items.push_back(item);
         return true;
     }
}

bool Room::removeItem(const Item &item) {
    auto item_pos = std::find(items.begin(), items.end(), item);
    if (item_pos != items.end()) {
        items.erase(item_pos);
        return true;
    } else
         return false;
}

void Room::describe() const {
    if (visited){
        std::cout << "Welcome back to " << name << "!" << std::endl;
    } else {
        std::cout << "Welcome to " << name << "!" << std::endl;
    }

    std::cout << description << std::endl;
    std::cout << "There are " << getNumItems() << " items here" << std::endl;
}

void Room::markVisited() {
    visited = true;
}

int Room::getNumItems() const {
    return static_cast<int>(items.size());
}

void Room::setName(const std::string &name_val) {
    name = name_val;
}

void Room::setDescription(const std::string &description_val) {
    description = description_val;
}

const std::string &Room::getName() const {
    return name;
}

const std::string &Room::getDescription() const {
    return description;
}

const std::vector<Item> &Room::getItems() const {
    return items;
}

const std::unordered_map<std::string, std::shared_ptr<Room>> &Room::getExits() const {
    return exits;
}

bool Room::alreadyVisited() const {
    return visited;
}

bool Room::hasExit(const std::string& direction) const {
    return exits.find(direction) != exits.end();
}

void Room::listExits() const {
    std::cout << "Available exits: ";
    for (const auto& [direction, room] : exits) {
        std::cout << direction << " ";
    }
    std::cout << std::endl;
}
