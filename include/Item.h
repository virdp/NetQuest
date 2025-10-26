#ifndef _ITEM_H_
#define _ITEM_H_
#include <ostream>
#include <string>

class Item {
    friend std::ostream& operator<<(std::ostream& os, const Item& item);

    std::string name;
    std::string description;
    bool isPortable;
    int weight;
public:
    Item(const std::string &name_val, const std::string &description_val, bool isPortable_val, int weight_val);
    bool operator==(const Item &rhs) const;

    const std::string &examine() const;
    const std::string &getName() const;
    const std::string &getDescription() const;
    bool getPortable() const;
    int getWeight() const;
};
#endif // _ITEM_H_
