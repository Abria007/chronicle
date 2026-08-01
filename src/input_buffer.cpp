#include "input_buffer.hpp"

InputBuffer::InputBuffer()
{
    historyCount=0;
}

void InputBuffer::setInput(const std::string& input)
{
    command= trim(input);
    historyCount++;
}

std::string InputBuffer::getInput() const
{
    return command;
}

int InputBuffer::getHistoryCount() const
{
    return historyCount;
}

std::string InputBuffer::trim(const std::string& str)
{
    size_t first=str.find_first_not_of("\t");
    if(first==std::string::npos)
        return "";

    size_t last=str.find_last_not_of("\t");

    return str.substr(first,last-first+1);
}