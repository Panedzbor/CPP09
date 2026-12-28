#include "BitcoinExchange.hpp"
#include <iostream>

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cout << "Usage: ./btc <input filename>\n";
        return 1;
    }
    
    BitcoinExchange btc(argv[1]);
    btc.run();
    
    return 0;
}