#include "Direction.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>

Direction DirectionUtil::stringToDirection(const std::string& dir) {
    std::string lowerDir = dir;
    std::transform(lowerDir.begin(), lowerDir.end(), lowerDir.begin(), ::tolower);
    
    static const std::unordered_map<std::string, Direction> dirMap = {
        {"north", Direction::NORTH}, {"n", Direction::NORTH},
        {"south", Direction::SOUTH}, {"s", Direction::SOUTH},
        {"east", Direction::EAST}, {"e", Direction::EAST},
        {"west", Direction::WEST}, {"w", Direction::WEST},
        {"up", Direction::UP}, {"u", Direction::UP},
        {"down", Direction::DOWN}, {"d", Direction::DOWN},
        {"northeast", Direction::NORTHEAST}, {"ne", Direction::NORTHEAST},
        {"northwest", Direction::NORTHWEST}, {"nw", Direction::NORTHWEST},
        {"southeast", Direction::SOUTHEAST}, {"se", Direction::SOUTHEAST},
        {"southwest", Direction::SOUTHWEST}, {"sw", Direction::SOUTHWEST}
    };
    
    auto it = dirMap.find(lowerDir);
    if (it != dirMap.end()) {
        return it->second;
    }
    throw std::invalid_argument("Invalid direction: " + dir);
}

std::string DirectionUtil::directionToString(Direction dir) {
    switch (dir) {
        case Direction::NORTH: return "north";
        case Direction::SOUTH: return "south";
        case Direction::EAST: return "east";
        case Direction::WEST: return "west";
        case Direction::UP: return "up";
        case Direction::DOWN: return "down";
        case Direction::NORTHEAST: return "northeast";
        case Direction::NORTHWEST: return "northwest";
        case Direction::SOUTHEAST: return "southeast";
        case Direction::SOUTHWEST: return "southwest";
        default: return "unknown";
    }
}

bool DirectionUtil::isValidDirection(const std::string& dir) {
    try {
        stringToDirection(dir);
        return true;
    } catch (const std::invalid_argument&) {
        return false;
    }
}

std::string DirectionUtil::getOppositeDirection(const std::string& dir) {
    std::string lowerDir = dir;
    std::transform(lowerDir.begin(), lowerDir.end(), lowerDir.begin(), ::tolower);
    
    static const std::unordered_map<std::string, std::string> oppositeMap = {
        {"north", "south"}, {"n", "s"},
        {"south", "north"}, {"s", "n"},
        {"east", "west"}, {"e", "w"},
        {"west", "east"}, {"w", "e"},
        {"up", "down"}, {"u", "d"},
        {"down", "up"}, {"d", "u"},
        {"northeast", "southwest"}, {"ne", "sw"},
        {"southwest", "northeast"}, {"sw", "ne"},
        {"northwest", "southeast"}, {"nw", "se"},
        {"southeast", "northwest"}, {"se", "nw"}
    };
    
    auto it = oppositeMap.find(lowerDir);
    return (it != oppositeMap.end()) ? it->second : "";
}

Direction DirectionUtil::getOppositeDirection(Direction dir) {
    switch (dir) {
        case Direction::NORTH: return Direction::SOUTH;
        case Direction::SOUTH: return Direction::NORTH;
        case Direction::EAST: return Direction::WEST;
        case Direction::WEST: return Direction::EAST;
        case Direction::UP: return Direction::DOWN;
        case Direction::DOWN: return Direction::UP;
        case Direction::NORTHEAST: return Direction::SOUTHWEST;
        case Direction::SOUTHWEST: return Direction::NORTHEAST;
        case Direction::NORTHWEST: return Direction::SOUTHEAST;
        case Direction::SOUTHEAST: return Direction::NORTHWEST;
        default: 
            throw std::invalid_argument("Invalid direction");
    }
}
