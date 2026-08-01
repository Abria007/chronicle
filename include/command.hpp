#ifndef COMMAND_HPP
#define COMMAND_HPP

#include <string>
#include "world_state.hpp"

enum class ParseResult
{
    SUCCESS,
    SYNTAX_ERROR
};

enum class ExecResult
{
    SUCCESS,
    FAILURE
};

enum class CommandType
{
    SPAWN,
    LIST,
    UNKNOWN
};

struct Command
{
    CommandType type = CommandType::UNKNOWN;
    unsigned int id = 0;
    std::string username;
    std::string email;
};

ParseResult parseCommand(
    const std::string& input,
    Command& command,
    std::string& errorMessage
);

ExecResult executeCommand(
    const Command& command,
    WorldState& world
);

#endif