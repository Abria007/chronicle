#include "console.hpp"
#include "input_buffer.hpp"
#include "command.hpp"
#include "world_state.hpp"
#include <iostream>
#include <string>

AppState processSystemCommand(const std::string& command)
{
    if(command==".help")
    {
        std::cout << ".quit     Shut down the world engine\n";
        std::cout << ".help     Show this message\n";
        std::cout << ".version  Show engine version\n";
        std::cout << ".status   Show world status\n";

        return AppState::SUCCESS;
    }

    if(command==".version")
    {
        std::cout << "Chronicle v0.1 - Ironhold World Engine\n";

        return AppState::SUCCESS;
    }

    if(command==".status")
    {
        std::cout << "World: offline\n";
    
        return AppState::SUCCESS;
    }

    if(command==".quit")
    {
        std::cout << "EXIT detected\n";
        return AppState::EXIT;
    }

    std::cout << "Unknown command. Try .help\n";

    return AppState::UNKNOWN;

}

void runConsole()
{
    InputBuffer buffer;
    WorldState world;

    while(true)
    {
        std::cout << "ironhold> ";
        std::string input;

        if(!std::getline(std::cin, input))
        {
            std::cout << '\n';
            break;
        }
        buffer.setInput(input);
        std::string command=buffer.getInput();
        if (command.empty())
        {
            continue;
        }

        if(command[0]=='.')
        {
            AppState state=processSystemCommand(command);

            if(state==AppState::EXIT)
            {
                break;
            }
        }
        else
        {
            Command parsedCommand;
            std::string errorMessage;

            ParseResult result = parseCommand(command, parsedCommand, errorMessage);

            if (result == ParseResult::SUCCESS)
            {
                executeCommand(parsedCommand, world);
            }
            else
            {
                std::cout << "Error: " << errorMessage << '\n';
            }
        }
    }
}