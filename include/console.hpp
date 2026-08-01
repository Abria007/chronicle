#ifndef CONSOLE_HPP
#define CONSOLE_HPP
#include <string>
#include "application_state.hpp"

void runConsole();
AppState processSystemCommand(const std::string& command);
void processWorldCommand(const std::string& command);

#endif