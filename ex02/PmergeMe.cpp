#include "PmergeMe.hpp"
#include <stdexcept>
#include <cctype>
#include <limits>
#include <algorithm>

PmergeMe::PmergeMe(std::string sequence)
:   strSequence(sequence)
{
    parseAndValidate();
    runSort(deqSequence);
}

PmergeMe::PmergeMe(const PmergeMe& source)
:   strSequence(source.strSequence),
    deqSequence(source.deqSequence),
    vecSequence(source.vecSequence)
{}

PmergeMe& PmergeMe::operator=(const PmergeMe& source)
{
    if (this == &source)
        return *this;
    
    strSequence = source.strSequence;
    deqSequence = source.deqSequence;
    vecSequence = source.vecSequence;

    return *this;
}

PmergeMe::~PmergeMe()
{}

void PmergeMe::parseAndValidate()
{
    std::string buffer;

    for (size_t i = 0; i < strSequence.size(); ++i)
    {
        if (strSequence[i] == ' ')
        {
            if (!buffer.empty())
                recordValue(buffer);
            buffer.clear();
            continue;
        }
            
        if (!std::isdigit(static_cast<unsigned char>(strSequence[i])))
            throw std::runtime_error("Error");
        
        buffer += strSequence[i];    
    }
    
    if (!buffer.empty())
        recordValue(buffer);
    buffer.clear();
}

void PmergeMe::recordValue(const std::string& val)
{
    char* end;
    long n = std::strtol(val.c_str(), &end, 10);
    if (errno == ERANGE || n > std::numeric_limits<unsigned int>::max())
        throw std::runtime_error("Error");
    
    Element el;
    el.number = static_cast<unsigned int>(n);
    el.straggler = false;
    
    deqSequence.push_back(el);
    vecSequence.push_back(el);
}

void fillPairs(const std::deque<Element>& sequence, std::deque<std::pair<Element, Element>>& pairs, Element& straggler)
{
    Element a, b;
    size_t count = 0;
    bool odd = false;

    for (size_t i = 0; i < sequence.size(); ++i)
    {
        if (i % 2)
        {
            a = sequence[i];
            odd = true;
        }
        else
        {
            odd = false;
            count++;
            b = sequence[i];
            b.pair.push_back(count);
            a.pair.push_back(count);
            pairs.emplace_back(a, b);
        }
    }

    if (odd)
    {
        straggler = a;
        straggler.straggler = true;
    }
}

void internSortPairs(std::deque<std::pair<Element, Element>>& pairs)
{
    for (size_t i = 0; i < pairs.size(); ++i)
    {
        if (pairs[i].second.number > pairs[i].first.number)
            std::swap(pairs[i].first, pairs[i].second);
    }
}

void extractLargerNums(const std::deque<std::pair<Element, Element>>& pairs, std::deque<Element>& largerNums)
{
    for (size_t i = 0; i < pairs.size(); ++i)
        largerNums.push_back(pairs[i].second);
}

std::deque<Element> convertPairsToSequence(const std::deque<std::pair<Element, Element>>& pairs)
{
    std::deque<Element> sequence;

    for (size_t i = 0; i < pairs.size(); ++i)
    {
        sequence.push_back(pairs[i].first);
        sequence.push_back(pairs[i].second);
    }
    
    return sequence;
}

void sortPairs(std::deque<std::pair<Element, Element>>& pairs, const std::deque<Element>& largerNums_sorted)
{
    std::deque<std::pair<Element, Element>> temp;

    for (size_t i = 0; i < largerNums_sorted.size(); ++i)
    {
        unsigned int pair_index = largerNums_sorted[i].pair.back();
        temp.push_back(pairs[pair_index]);
    }

    pairs.clear();
    pairs = temp;
}

std::deque<unsigned int> Jacobsthal_calc(size_t pairsCount)
{
    std::deque<unsigned int> Jacobsthal_numbers;

    Jacobsthal_numbers[0] = 0;
    Jacobsthal_numbers[1] = 1;

    for (size_t J = 2; J < pairsCount; ++J)
        Jacobsthal_numbers[J] = Jacobsthal_numbers[J-1] + 2 * Jacobsthal_numbers[J-2];
}

void removeIndexLayer(std::deque<Element>& largerNums_sorted)
{
    for (size_t i = 0; i < largerNums_sorted.size(); ++i)
        largerNums_sorted[i].pair.pop_back();
}

bool elementLess(const Element& a, const Element& b)
{
    return a.number < b.number;
}

void binarySort(std::deque<Element>& mainChain, const std::deque<Element>& insertionGroup)
{
    Element value;

    for (size_t i = 0; i < insertionGroup.size(); ++i)
    {
        value = insertionGroup[i];
        std::deque<Element>::iterator bound = std::find_if(mainChain.begin(), mainChain.end(), value.pair.back() == bound->pair.back());

        if (bound == mainChain.end())
            throw std::runtime_error("Error");

        std::deque<Element>::iterator position = std::lower_bound(mainChain.begin(), bound, value, elementLess);
        mainChain.insert(position, value);
    }  
}

void insertSmallerNums(std::deque<Element>& mainChain, std::deque<std::pair<Element, Element>>& pairs, Element straggler, const std::deque<unsigned int>& Jacobsthal_numbers)
{
    std::deque<Element> insertionGroup;
    
    for (size_t i = 1; i < Jacobsthal_numbers.size(); ++i)
    {
        insertionGroup.clear();
        unsigned int maxIndex = Jacobsthal_numbers[i];
        unsigned int minIndex = Jacobsthal_numbers[i - 1];

        maxIndex = maxIndex > pairs.size() ? pairs.size() : maxIndex;

        for (unsigned int j = maxIndex; j > minIndex; --j)
            insertionGroup.push_back(pairs[j-1].first);

        binarySort(mainChain, insertionGroup);
    }

    if (straggler.straggler)
    {
        insertionGroup.clear();
        insertionGroup.push_back(straggler);
        binarySort(mainChain, insertionGroup);
    }
}

std::deque<Element> PmergeMe::runSort(const std::deque<Element>& deqSequence)
{
    std::deque<std::pair<Element, Element>> pairs;
    Element straggler {0};
    std::deque<Element> largerNums;
    std::deque<Element> largerNums_sorted;
    std::deque<Element> mainChain;
    
    fillPairs(deqSequence, pairs, straggler);
    internSortPairs(pairs);
    if (pairs.size() == 1)
        return convertPairsToSequence(pairs);
    extractLargerNums(pairs, largerNums);
    largerNums_sorted = runSort(largerNums);
    removeIndexLayer(largerNums_sorted);
    sortPairs(pairs, largerNums_sorted);
    extractLargerNums(pairs, mainChain);
    
    std::deque<unsigned int> Jacobsthal_numbers = Jacobsthal_calc(pairs.size());

    insertSmallerNums(mainChain, pairs, straggler, Jacobsthal_numbers);
}

