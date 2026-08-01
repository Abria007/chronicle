#ifndef INPUT_BUFFER_HPP
#define INPUT_BUFFER_HPP

#include <string>

class InputBuffer
{
    private:
        std::string command; //.help, .quit etc..
        int historyCount;

        //Private member function because only input buffer should know how trimming works (Encapsulation)
        std:: string trim(const std::string& str);

    public:
        InputBuffer();

        void setInput(const std::string& input);
        std:: string getInput() const;
        int getHistoryCount() const;
        
};

#endif