#ifndef _ROOM_H_
#define _ROOM_H_
#include "Item.h"
#include "Direction.h"
#include <string>
#include <memory>
#include <vector>
#include <unordered_map>

class Room {
    std::string name;
    std::string description;
    std::vector<Item> items;
    std::unordered_map<std::string, std::shared_ptr<Room>> exits;
    bool visited;
public:
    Room(const std::string &name_val, const std::string &description_val);
    Room(const std::string &name_val, const std::string &description_val, const std::vector<Item> &items_val);
    Room(const std::string &name_val, const std::string &description_val, const std::vector<Item> &items_val, const std::unordered_map<std::string, std::shared_ptr<Room>> &exits_val);
    bool setExit(const std::string &direction, const std::shared_ptr<Room> &target_room);
    bool removeExit(const std::string &direction);
    bool addItem(const Item &item);
    bool removeItem(const Item &item);
    void describe() const;
    std::shared_ptr<Room> getExit(const std::string& direction) const;
    void markVisited();
    int getNumItems() const;

    void setName(const std::string &name_val);
    void setDescription(const std::string &description_val);
    const std::string &getName() const;
    const std::string &getDescription() const;
    const std::vector<Item> &getItems() const;
    const std::unordered_map<std::string, std::shared_ptr<Room>> &getExits() const;
    bool alreadyVisited() const;
    bool hasExit(const std::string& direction) const;
    void listExits() const;
};
#endif // _ROOM_H_
