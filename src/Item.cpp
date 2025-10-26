#include "Item.h"

Item::Item(const std::string &name_val, const std::string &description_val, bool isPortable_val, int weight_val)
    : name{name_val}, description{description_val}, isPortable{isPortable_val}, weight{weight_val} {
}

bool Item::operator==(const Item &rhs) const {
    return (this->name == rhs.name);
}

std::ostream& operator<<(std::ostream& os, const Item& item) {
    os << item.name;
    if (!item.isPortable) {
        os << " (fixed)";
    }
    if (item.weight > 0) {
        os << " (" << item.weight << " kgs)";
    }
    return os;
}

const std::string &Item::getName() const {
    return name;
}

const std::string &Item::getDescription() const {
    return description;
}

const std::string &Item::examine() const {
    return getDescription();
}

bool Item::getPortable() const {
    return isPortable;
}

int Item::getWeight() const {
    return weight;
}
