#include "command.hpp"
#include "player.hpp"
#include <sstream>
#include <iostream>

ParseResult parseCommand(const std::string& input, Command& command, std::string& errorMessage)
{
    std::stringstream ss(input);

    std::string action;
    ss >> action;

    if (action == "SPAWN")
    {
        command.type = CommandType::SPAWN;

        std::string entity;

        if (!(ss >> entity))
        {
            errorMessage = "Expected entity type.";
            return ParseResult::SYNTAX_ERROR;
        }

        if (entity != "PLAYER")
        {
            errorMessage = "Unknown entity type.";
            return ParseResult::SYNTAX_ERROR;
        }

        int id;

        if (!(ss >> id))
        {
            errorMessage = "Invalid ID.";
            return ParseResult::SYNTAX_ERROR;
        }

        if (id <= 0)
        {
            errorMessage = "ID must be positive.";
            return ParseResult::SYNTAX_ERROR;
        }

        command.id = static_cast<unsigned int>(id);

        if (!(ss >> command.username))
        {
            errorMessage = "Missing username.";
            return ParseResult::SYNTAX_ERROR;
        }

        if (command.username.length() > 32)
        {
            errorMessage = "Username too long (max 32 chars).";
            return ParseResult::SYNTAX_ERROR;
        }

        if (!(ss >> command.email))
        {
            errorMessage = "Missing email.";
            return ParseResult::SYNTAX_ERROR;
        }

        if (command.email.length() > 255)
        {
            errorMessage = "Email too long (max 255 chars).";
            return ParseResult::SYNTAX_ERROR;
        }

        std::string extra;

        if (ss >> extra)
        {
            errorMessage = "Too many arguments.";
            return ParseResult::SYNTAX_ERROR;
        }
    }
    else if (action == "LIST")
    {
        command.type = CommandType::LIST;

        std::string entity;

        if (!(ss >> entity))
        {
            errorMessage = "Expected entity type.";
            return ParseResult::SYNTAX_ERROR;
        }

        if (entity != "PLAYERS")
        {
            errorMessage = "Unknown entity type.";
            return ParseResult::SYNTAX_ERROR;
        }

        std::string extra;

        if (ss >> extra)
        {
            errorMessage = "Too many arguments.";
            return ParseResult::SYNTAX_ERROR;
        }
    }
    else
    {
        errorMessage = "Unknown command.";
        return ParseResult::SYNTAX_ERROR;
    }

    return ParseResult::SUCCESS;
}

ExecResult executeCommand(const Command& command, WorldState& world)
{
    if (command.type == CommandType::SPAWN)
    {
        if(world.playerExists(command.id))
        {
            std::cout << "Error: Player ID already exists.\n";
            return ExecResult::FAILURE;
        }
        
        Player player;

        player.id = command.id;
        player.username = command.username;
        player.email = command.email;

        world.addPlayer(player);

        std::cout << "Spawned.\n";

        return ExecResult::SUCCESS;
    }

    if (command.type == CommandType::LIST)
    {
        const auto& players = world.getPlayers();

        for (const auto& player : players)
        {
            std::cout
                << "[" << player.id << "] "
                << player.username
                << " <" << player.email << ">\n";
        }

        std::cout << players.size() << " entities.\n";

        return ExecResult::SUCCESS;
    }

    return ExecResult::FAILURE;
}