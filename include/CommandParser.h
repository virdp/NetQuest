#ifndef _COMMAND_PARSER_H_
#define _COMMAND_PARSER_H_
#include <string>
#include <vector>

/**
 * @brief Enumeration of all supported game commands
 */
enum class Command {
    MOVE,           ///< Movement commands (go, north, south, etc.)
    LOOK,           ///< Look at current room
    LOOK_AROUND,    ///< List items in current room
    TAKE,           ///< Pick up an item
    DROP,           ///< Drop an item
    INVENTORY,      ///< Show player inventory
    EXAMINE,        ///< Examine an item closely
    HELP,           ///< Show help information
    QUIT,           ///< Exit the game
    UNKNOWN         ///< Unrecognized command
};

/**
 * @brief Static utility class for parsing natural language commands into game actions.
 * 
 * The CommandParser is responsible for:
 * - Converting user input strings into Command enums
 * - Tokenizing input for parameter extraction
 * - Handling command aliases and variations
 * - Extracting target objects (items, directions) from commands
 * 
 * This class is stateless and uses only static methods, making it easy to use
 * from any part of the game without creating instances.
 */
class CommandParser {
public:
    /**
     * @brief Parse a command string and return the corresponding Command enum
     * @param input Raw command string from user
     * @return Command enum representing the parsed command
     */
    static Command parseCommand(const std::string &input);
    
    /**
     * @brief Split input string into individual words/tokens
     * @param input Raw command string
     * @return Vector of lowercase tokens
     */
    static std::vector<std::string> tokenize(const std::string &input);
    
    /**
     * @brief Extract the target object from a tokenized command
     * @param tokens Vector of command tokens
     * @return Target string (item name, direction, etc.) or empty string if none
     */
    static std::string getTarget(const std::vector<std::string> &tokens);
};
#endif // _COMMAND_PARSER_H_
