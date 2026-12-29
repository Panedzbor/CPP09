#include "RPN.hpp"
#include <iostream>

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cout << "Usage: ./RPN <expression>\n";
        return 1;
    }
    
    try
    {
        RPN rpn(argv[1]);
        rpn.processInput();
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
    
    return 0;
}