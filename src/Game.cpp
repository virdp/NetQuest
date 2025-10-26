#include "Game.h"
#include <iostream>
#include <algorithm>

Game::Game(const std::string& playerName) 
    : world{playerName}, running{false} {
}

void Game::run() {
    std::cout << "Welcome to NetQuest!" << std::endl;
    std::cout << "Type 'help' for available commands." << std::endl;
    
    initializeWorld();
    running = true;
    
    std::string input;
    while (running) {
        std::cout << "\n> ";
        std::getline(std::cin, input);
        
        if (!input.empty()) {
            processCommand(input);
        }
    }
    
    std::cout << "Thanks for playing NetQuest!" << std::endl;
}

void Game::processCommand(const std::string &input) {
    // Handle empty or whitespace-only input
    if (input.empty() || input.find_first_not_of(" \t\n\r") == std::string::npos) {
        std::cout << "Please enter a command. Type 'help' for available commands." << std::endl;
        return;
    }
    
    auto tokens = CommandParser::tokenize(input);
    if (tokens.empty()) {
        std::cout << "Please enter a command. Type 'help' for available commands." << std::endl;
        return;
    }
    
    auto command = CommandParser::parseCommand(input);
    
    switch (command) {
        case Command::MOVE: {
            std::string direction = CommandParser::getTarget(tokens);
            if (!direction.empty()) {
                if (world.movePlayer(direction)) {
                    auto currentRoom = world.getPlayer().getCurrentRoom();
                    if (currentRoom && !currentRoom->alreadyVisited()) {
                        currentRoom->markVisited();
                    }
                    world.describeCurrentRoom();
                }
            } else {
                std::cout << "Move where? Try 'go north' or just 'north'." << std::endl;
            }
            break;
        }
        
        case Command::LOOK: {
            world.describeCurrentRoom();
            break;
        }
        
        case Command::LOOK_AROUND: {
            lookAround();
            break;
        }
            
        case Command::TAKE: {
            std::string itemName = CommandParser::getTarget(tokens);
            if (!itemName.empty()) {
                takeItem(itemName);
            } else {
                std::cout << "Take what?" << std::endl;
            }
            break;
        }
        
        case Command::DROP: {
            std::string itemName = CommandParser::getTarget(tokens);
            if (!itemName.empty()) {
                dropItem(itemName);
            } else {
                std::cout << "Drop what?" << std::endl;
            }
            break;
        }
        
        case Command::INVENTORY: {
            world.getPlayer().listInventory();
            break;
        }
            
        case Command::EXAMINE: {
            std::string target = CommandParser::getTarget(tokens);
            if (!target.empty()) {
                examineItem(target);
            } else {
                std::cout << "Examine what?" << std::endl;
            }
            break;
        }
        
        case Command::HELP: {
            showHelp();
            break;
        }
            
        case Command::QUIT: {
            std::cout << "Are you sure you want to quit? (y/n): ";
            std::string confirm;
            std::getline(std::cin, confirm);
            std::transform(confirm.begin(), confirm.end(), confirm.begin(), ::tolower);
            if (confirm == "y" || confirm == "yes") {
                running = false;
            }
            break;
        }
            
        case Command::UNKNOWN: {
            std::cout << "I don't understand '" << tokens[0] << "'. Type 'help' for available commands." << std::endl;
            break;
        }
    }
}

void Game::initializeWorld() {
    // Create rooms
    world.createRoom("forest", "You are in a dense forest. Tall trees surround you, their branches creating a canopy overhead.");
    world.createRoom("clearing", "You are in a peaceful clearing. Sunlight filters through the trees above.");
    world.createRoom("cave", "You are in a dark cave. Water drips from the ceiling and echoes through the chambers.");
    world.createRoom("lake", "You are by a crystal clear lake. Fish swim lazily in the depths below.");
    world.createRoom("mountain", "You are on a rocky mountain path. The air is thin and the view is spectacular.");
    world.createRoom("valley", "You are in a green valley. Wildflowers bloom everywhere and a gentle breeze flows.");
    world.createRoom("ruins", "You stand among ancient stone ruins. Mysterious symbols are carved into the weathered walls.");
    world.createRoom("bridge", "You are on an old wooden bridge spanning a rushing river below.");
    world.createRoom("tower", "You are at the base of a tall stone tower. A spiral staircase winds upward into darkness.");
    world.createRoom("dungeon", "You are in a musty underground dungeon. Iron bars and chains hang from the walls.");
    world.createRoom("garden", "You are in an overgrown garden. Wild roses and ivy have taken over the once-manicured paths.");
    world.createRoom("treasury", "You are in a hidden treasury chamber. Gold coins glint in the dim light.");
    
    // Link rooms to create an interconnected world
    world.linkRooms("forest", "clearing", "north");
    world.linkRooms("clearing", "cave", "east");
    world.linkRooms("clearing", "lake", "west");
    world.linkRooms("clearing", "mountain", "north");
    world.linkRooms("cave", "dungeon", "down");
    world.linkRooms("lake", "bridge", "north");
    world.linkRooms("bridge", "valley", "west");
    world.linkRooms("mountain", "tower", "up");
    world.linkRooms("valley", "garden", "south");
    world.linkRooms("garden", "ruins", "east");
    world.linkRooms("ruins", "treasury", "north");
    world.linkRooms("tower", "treasury", "east");
    
    // Add items to rooms
    auto forestRoom = world.getRoom("forest");
    if (forestRoom) {
        forestRoom->addItem(Item("stick", "A sturdy wooden stick, perfect for hiking", true, 1));
        forestRoom->addItem(Item("mushroom", "A red spotted mushroom. It looks poisonous", true, 0));
        forestRoom->addItem(Item("tree", "A massive oak tree with thick bark", false, 0));
    }
    
    auto clearingRoom = world.getRoom("clearing");
    if (clearingRoom) {
        clearingRoom->addItem(Item("flower", "A beautiful wildflower with purple petals", true, 0));
        clearingRoom->addItem(Item("rock", "A smooth river rock, worn by time", true, 2));
    }
    
    auto caveRoom = world.getRoom("cave");
    if (caveRoom) {
        caveRoom->addItem(Item("torch", "A flickering torch mounted on the wall", false, 0));
        caveRoom->addItem(Item("crystal", "A glowing blue crystal that pulses with inner light", true, 1));
        caveRoom->addItem(Item("bones", "Old bones scattered on the cave floor", true, 1));
    }
    
    auto lakeRoom = world.getRoom("lake");
    if (lakeRoom) {
        lakeRoom->addItem(Item("fish", "A silvery fish swimming near the shore", false, 0));
        lakeRoom->addItem(Item("shell", "A beautiful conch shell", true, 1));
        lakeRoom->addItem(Item("water", "The crystal clear lake water", false, 0));
    }
    
    auto mountainRoom = world.getRoom("mountain");
    if (mountainRoom) {
        mountainRoom->addItem(Item("pickaxe", "A rusty old pickaxe left by miners", true, 5));
        mountainRoom->addItem(Item("rope", "A coil of sturdy climbing rope", true, 3));
        mountainRoom->addItem(Item("boulder", "A massive boulder blocking part of the path", false, 0));
    }
    
    auto valleyRoom = world.getRoom("valley");
    if (valleyRoom) {
        valleyRoom->addItem(Item("berries", "Sweet wild berries growing on bushes", true, 0));
        valleyRoom->addItem(Item("feather", "A colorful bird feather", true, 0));
    }
    
    auto ruinsRoom = world.getRoom("ruins");
    if (ruinsRoom) {
        ruinsRoom->addItem(Item("tablet", "An ancient stone tablet with mysterious writing", true, 4));
        ruinsRoom->addItem(Item("statue", "A crumbling statue of an unknown figure", false, 0));
        ruinsRoom->addItem(Item("gem", "A precious emerald hidden among the rubble", true, 1));
    }
    
    auto bridgeRoom = world.getRoom("bridge");
    if (bridgeRoom) {
        bridgeRoom->addItem(Item("plank", "A loose wooden plank from the bridge", true, 2));
        bridgeRoom->addItem(Item("nail", "A rusty iron nail", true, 0));
    }
    
    auto towerRoom = world.getRoom("tower");
    if (towerRoom) {
        towerRoom->addItem(Item("key", "An ornate brass key", true, 0));
        towerRoom->addItem(Item("book", "A leather-bound tome filled with arcane knowledge", true, 2));
        towerRoom->addItem(Item("candle", "A half-melted wax candle", true, 0));
    }
    
    auto dungeonRoom = world.getRoom("dungeon");
    if (dungeonRoom) {
        dungeonRoom->addItem(Item("chain", "A heavy iron chain", true, 8));
        dungeonRoom->addItem(Item("skull", "A human skull, yellowed with age", true, 1));
        dungeonRoom->addItem(Item("bars", "Rusted iron prison bars", false, 0));
    }
    
    auto gardenRoom = world.getRoom("garden");
    if (gardenRoom) {
        gardenRoom->addItem(Item("rose", "A beautiful red rose with sharp thorns", true, 0));
        gardenRoom->addItem(Item("seeds", "A packet of flower seeds", true, 0));
        gardenRoom->addItem(Item("fountain", "An old stone fountain, no longer working", false, 0));
    }
    
    auto treasuryRoom = world.getRoom("treasury");
    if (treasuryRoom) {
        treasuryRoom->addItem(Item("gold", "A handful of gold coins", true, 2));
        treasuryRoom->addItem(Item("crown", "A jeweled crown fit for royalty", true, 3));
        treasuryRoom->addItem(Item("chest", "A heavy wooden treasure chest", false, 0));
        treasuryRoom->addItem(Item("ruby", "A blood-red ruby that sparkles brilliantly", true, 1));
    }
    
    // Set starting room
    world.setPlayerStartRoom("forest");
    world.describeCurrentRoom();
}

void Game::takeItem(const std::string& itemName) {
    auto currentRoom = world.getPlayer().getCurrentRoom();
    if (!currentRoom) {
        std::cout << "You are nowhere! This shouldn't happen." << std::endl;
        return;
    }
    
    // Find item in current room (case-insensitive)
    const auto& roomItems = currentRoom->getItems();
    auto itemIt = std::find_if(roomItems.begin(), roomItems.end(),
        [&itemName](const Item& item) {
            std::string itemLower = item.getName();
            std::string searchLower = itemName;
            std::transform(itemLower.begin(), itemLower.end(), itemLower.begin(), ::tolower);
            std::transform(searchLower.begin(), searchLower.end(), searchLower.begin(), ::tolower);
            return itemLower == searchLower;
        });
    
    if (itemIt != roomItems.end()) {
        if (itemIt->getPortable()) {
            world.getPlayer().takeItem(*itemIt);
            currentRoom->removeItem(*itemIt);
            std::cout << "Taken: " << itemIt->getName() << std::endl;
        } else {
            std::cout << "You can't take the " << itemIt->getName() << ". It's fixed in place." << std::endl;
        }
    } else {
        std::cout << "There's no '" << itemName << "' here. Try 'look around' to see what's available." << std::endl;
    }
}

void Game::dropItem(const std::string& itemName) {
    auto currentRoom = world.getPlayer().getCurrentRoom();
    if (!currentRoom) {
        std::cout << "You are nowhere! This shouldn't happen." << std::endl;
        return;
    }
    
    // Check if player has the item (case-insensitive)
    const auto& inventory = world.getPlayer().getInventory();
    auto itemIt = std::find_if(inventory.begin(), inventory.end(),
        [&itemName](const Item& item) {
            std::string itemLower = item.getName();
            std::string searchLower = itemName;
            std::transform(itemLower.begin(), itemLower.end(), itemLower.begin(), ::tolower);
            std::transform(searchLower.begin(), searchLower.end(), searchLower.begin(), ::tolower);
            return itemLower == searchLower;
        });
    
    if (itemIt != inventory.end()) {
        currentRoom->addItem(*itemIt);
        world.getPlayer().dropItem(*itemIt);
        // dropItem already prints a message
    } else {
        std::cout << "You don't have '" << itemName << "'. Check your inventory with 'i'." << std::endl;
    }
}

void Game::examineItem(const std::string& itemName) {
    auto currentRoom = world.getPlayer().getCurrentRoom();
    if (!currentRoom) {
        std::cout << "You are nowhere! This shouldn't happen." << std::endl;
        return;
    }
    
    // Check inventory first (case-insensitive)
    const auto& inventory = world.getPlayer().getInventory();
    auto itemIt = std::find_if(inventory.begin(), inventory.end(),
        [&itemName](const Item& item) {
            std::string itemLower = item.getName();
            std::string searchLower = itemName;
            std::transform(itemLower.begin(), itemLower.end(), itemLower.begin(), ::tolower);
            std::transform(searchLower.begin(), searchLower.end(), searchLower.begin(), ::tolower);
            return itemLower == searchLower;
        });
    
    if (itemIt != inventory.end()) {
        std::cout << "From your inventory - " << itemIt->examine() << std::endl;
        return;
    }
    
    // Check current room (case-insensitive)
    const auto& roomItems = currentRoom->getItems();
    itemIt = std::find_if(roomItems.begin(), roomItems.end(),
        [&itemName](const Item& item) {
            std::string itemLower = item.getName();
            std::string searchLower = itemName;
            std::transform(itemLower.begin(), itemLower.end(), itemLower.begin(), ::tolower);
            std::transform(searchLower.begin(), searchLower.end(), searchLower.begin(), ::tolower);
            return itemLower == searchLower;
        });
    
    if (itemIt != roomItems.end()) {
        std::cout << itemIt->examine() << std::endl;
    } else {
        std::cout << "You don't see '" << itemName << "' here or in your inventory." << std::endl;
    }
}

void Game::lookAround() {
    auto currentRoom = world.getPlayer().getCurrentRoom();
    if (!currentRoom) {
        std::cout << "You are nowhere!" << std::endl;
        return;
    }
    
    const auto& items = currentRoom->getItems();
    
    if (items.empty()) {
        std::cout << "You don't see any items here." << std::endl;
    } else {
        std::cout << "\n=== Items in this room ===" << std::endl;
        for (size_t i = 0; i < items.size(); ++i) {
            std::cout << (i + 1) << ". " << items[i].getName();
            if (!items[i].getPortable()) {
                std::cout << " (cannot be taken)";
            }
            std::cout << std::endl;
        }
        std::cout << "===========================" << std::endl;
    }
    
    // Also show exits
    const auto& exits = currentRoom->getExits();
    if (!exits.empty()) {
        std::cout << "\nExits: ";
        for (const auto& [direction, room] : exits) {
            std::cout << direction << " ";
        }
        std::cout << std::endl;
    }
}

void Game::showHelp() {
    std::cout << "\n=== NetQuest Help ===" << std::endl;
    std::cout << "Movement:" << std::endl;
    std::cout << "  go <direction>, <direction> - Move in a direction" << std::endl;
    std::cout << "  north, n, south, s, east, e, west, w, up, u, down, d" << std::endl;
    std::cout << "\nItems:" << std::endl;
    std::cout << "  take <item> - Pick up an item" << std::endl;
    std::cout << "  drop <item> - Drop an item" << std::endl;
    std::cout << "  examine <item> - Look at an item closely" << std::endl;
    std::cout << "  inventory, i - Show your inventory" << std::endl;
    std::cout << "\nLooking around:" << std::endl;
    std::cout << "  look - Describe current location" << std::endl;
    std::cout << "  look around, look items, items - List items in current room" << std::endl;
    std::cout << "  search - Search current room for items" << std::endl;
    std::cout << "\nOther:" << std::endl;
    std::cout << "  help, h - Show this help" << std::endl;
    std::cout << "  quit, q - Exit the game" << std::endl;
    std::cout << "====================" << std::endl;
}
