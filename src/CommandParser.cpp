#include "CommandParser.h"
#include "Direction.h"  // Add this include
#include <algorithm>
#include <sstream>
#include <cctype>

Command CommandParser::parseCommand(const std::string &input) {
    auto tokens = tokenize(input);
    if (tokens.empty()) {
        return Command::UNKNOWN;
    }
    
    std::string command = tokens[0];
    
    // Check if it's a direction command
    if (DirectionUtil::isValidDirection(command)) {
        return Command::MOVE;
    }
    
    // Movement commands
    if (command == "go" || command == "move" || command == "walk") {
        return Command::MOVE;
    }
    
    // Look commands
    if (command == "look") {
        if (tokens.size() > 1 && (tokens[1] == "around" || tokens[1] == "items")) {
            return Command::LOOK_AROUND;
        }
        return Command::LOOK;
    }
    if (command == "l" || command == "describe") {
        return Command::LOOK;
    }
    
    // Look around commands
    if (command == "items" || command == "search") {
        return Command::LOOK_AROUND;
    }
    
    // Take commands
    if (command == "take" || command == "get" || command == "pick" || command == "grab") {
        return Command::TAKE;
    }
    
    // Drop commands
    if (command == "drop" || command == "put" || command == "place") {
        return Command::DROP;
    }
    
    // Inventory commands
    if (command == "inventory" || command == "i" || command == "inv") {
        return Command::INVENTORY;
    }
    
    // Examine commands
    if (command == "examine" || command == "x" || command == "inspect") {
        return Command::EXAMINE;
    }
    
    // Help commands
    if (command == "help" || command == "h" || command == "?") {
        return Command::HELP;
    }
    
    // Quit commands
    if (command == "quit" || command == "q" || command == "exit" || command == "bye") {
        return Command::QUIT;
    }
    
    return Command::UNKNOWN;
}

std::vector<std::string> CommandParser::tokenize(const std::string &input) {
    std::vector<std::string> tokens;
    std::istringstream iss(input);
    std::string token;
    
    while (iss >> token) {
        // Convert to lowercase for consistency
        std::transform(token.begin(), token.end(), token.begin(), ::tolower);
        tokens.push_back(token);
    }
    
    return tokens;
}

std::string CommandParser::getTarget(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    
    // Handle movement commands specially
    if (tokens[0] == "go" || tokens[0] == "move" || tokens[0] == "walk") {
        return tokens.size() > 1 ? tokens[1] : "";
    }
    
    // For direction commands, return the direction itself
    if (DirectionUtil::isValidDirection(tokens[0])) {
        return tokens[0];
    }
    
    // For other commands, return the target object
    return tokens.size() > 1 ? tokens[1] : "";
}
