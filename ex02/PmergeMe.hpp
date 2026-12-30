#pragma once

#include <string>
#include <vector>
#include <deque>
#include <utility>

struct Element
{
    unsigned int number;
    std::deque<unsigned int> pair;
    bool straggler;
};

class PmergeMe {
    public:
        PmergeMe(std::string sequence);
        PmergeMe(const PmergeMe& source);
        PmergeMe& operator=(const PmergeMe& source);
        ~PmergeMe();

    private:
        std::string strSequence;
        std::deque<Element> deqSequence;
        std::vector<Element> vecSequence;

        void parseAndValidate();
        void recordValue(const std::string& val);
        static std::deque<Element> runSort(const std::deque<Element>& deqSequence);
        static std::vector<Element> runSort(const std::vector<Element>& vecSequence);
        void printResult(const std::deque<Element>& result, double dequeUs, double vectorUs);
};
