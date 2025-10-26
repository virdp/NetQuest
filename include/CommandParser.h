#ifndef _COMMAND_PARSER_H_
#define _COMMAND_PARSER_H_
#include <string>
#include <vector>

enum class Command {
    MOVE, LOOK, LOOK_AROUND, TAKE, DROP, INVENTORY, EXAMINE, HELP, QUIT, UNKNOWN
};

class CommandParser {
public:
    static Command parseCommand(const std::string &input);
    static std::vector<std::string> tokenize(const std::string &input);
    static std::string getTarget(const std::vector<std::string> &tokens);
};
#endif // _COMMAND_PARSER_H_
