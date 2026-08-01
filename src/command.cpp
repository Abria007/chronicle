#include "command.hpp"
#include <sstream>

ParseResult parseCommand(
    const std::string& input,
    Command& command,
    std::string& errorMessage)
{
    std::stringstream ss(input);

    std::string action;
    ss >> action;

   if (action == "SPAWN")
    {
        command.type = CommandType::SPAWN;
    }
    else if (action == "LIST")
    {
        command.type = CommandType::LIST;
    }
    else
    {
        errorMessage = "Unknown command.";
        return ParseResult::SYNTAX_ERROR;
    }

    return ParseResult::SUCCESS;
}