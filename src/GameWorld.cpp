#include "GameWorld.h"
#include "Direction.h"
#include <iostream>

GameWorld::GameWorld(const std::string &player_name)
    : player{Player{player_name, nullptr}} {
}

bool GameWorld::createRoom(const std::string &name, const std::string &description) {
    return rooms.insert({name, std::make_shared<Room>(name, description)}).second;
}

std::shared_ptr<Room> GameWorld::getRoom(const std::string& name) {
    auto it = rooms.find(name);
    if (it != rooms.end()) {
        return it->second;
    }
    return nullptr;
}

bool GameWorld::linkRooms(const std::string &room1_name, const std::string &room2_name,
                const std::string &direction1) {
    auto it1 {rooms.find(room1_name)};
    auto it2 {rooms.find(room2_name)};

    if (it1 != rooms.end() && it2 != rooms.end()) {
        auto room1 {it1->second};
        auto room2 {it2->second};
        room1->setExit(direction1, room2);

        std::string direction2 {DirectionUtil::getOppositeDirection(direction1)};
        if (!direction2.empty()) {
            room2->setExit(direction2, room1);
        }
        
        return true;
    }

    return false;
}

bool GameWorld::movePlayer(const std::string &direction) {
    if (!DirectionUtil::isValidDirection(direction)) {
        std::cout << "Invalid direction: " << direction << std::endl;
        return false;
    }
    
    auto currentRoom = player.getCurrentRoom();
    if (!currentRoom) return false;

    auto nextRoom = currentRoom->getExit(direction);
    if (nextRoom) {
        player.moveTo(nextRoom);
        return true;
    }
    
    std::cout << "You can't go " << direction << " from here." << std::endl;
    return false;
    
}

bool GameWorld::movePlayer(Direction direction) {
    return movePlayer(DirectionUtil::directionToString(direction));
}

void GameWorld::describeCurrentRoom() const {
    auto currentRoom {player.getCurrentRoom()};
    currentRoom->describe();
}

Player &GameWorld::getPlayer() {
    return player;
}

const Player &GameWorld::getPlayer() const {
    return player;
}

void GameWorld::setPlayerStartRoom(const std::string& roomName) {
    auto room = getRoom(roomName);
    if (room) {
        player.moveTo(room);
    }
}
