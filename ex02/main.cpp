#include "PmergeMe.hpp"
#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cout << "Provide some numbers for sorting\n";
        return 1;
    }

    std::string sequence;
    for (size_t i = 1; i < static_cast<size_t>(argc); ++i)
    {
        sequence += argv[i];
        sequence += " ";
    }

    try
    {
        PmergeMe pm(sequence);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    return 0;
}
