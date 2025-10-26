#ifndef _DIRECTION_H_
#define _DIRECTION_H_
#include <string>
#include <unordered_map>

enum class Direction {
    NORTH,
    SOUTH,
    EAST,
    WEST,
    UP,
    DOWN,
    NORTHEAST,
    NORTHWEST,
    SOUTHEAST,
    SOUTHWEST
};

class DirectionUtil {
public:
    static Direction stringToDirection(const std::string &dir);
    static std::string directionToString(Direction dir);
    static bool isValidDirection(const std::string &dir);
    static std::string getOppositeDirection(const std::string &dir);
    static Direction getOppositeDirection(Direction dir);
};

#endif // _DIRECTION_H_
