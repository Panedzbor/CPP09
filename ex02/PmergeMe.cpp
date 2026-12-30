#include "PmergeMe.hpp"
#include <stdexcept>
#include <cctype>
#include <limits>
#include <algorithm>
#include <iostream>
#include <cerrno>
#include <ctime>

bool isSameOutput(const std::deque<Element>& dresult, const std::vector<Element>& vresult)
{
    if (dresult.size() != vresult.size())
        return false;

    for (size_t i = 0; i < dresult.size(); ++i)
    {
        if (dresult[i].number != vresult[i].number)
            return false;
    }

    return true;
}

PmergeMe::PmergeMe(std::string sequence)
:   strSequence(sequence)
{
    parseAndValidate();

    std::cout << "Before:  " << strSequence << "\n";

    std::deque<Element> dresult;
    std::clock_t dequeStart = std::clock();

    if (deqSequence.size() != 1)
        dresult = runSort(deqSequence);
    else
        dresult = deqSequence;

    std::clock_t dequeEnd = std::clock();
    double dequeUs = 1000000.0 * (dequeEnd - dequeStart) / CLOCKS_PER_SEC;


    std::clock_t vectorStart = std::clock();
    std::vector<Element> vresult;

    if (vecSequence.size() != 1)
        vresult = runSort(vecSequence);
    else
        vresult = vecSequence;

    if (!isSameOutput(dresult, vresult))
        throw std::runtime_error("Error: outputs don't match");

    std::clock_t vectorEnd = std::clock();
    double vectorUs = 1000000.0 * (vectorEnd - vectorStart) / CLOCKS_PER_SEC;


    printResult(dresult, dequeUs, vectorUs);
}

void PmergeMe::printResult(const std::deque<Element>& result, double dequeUs, double vectorUs)
{
    std::cout << "After:   ";

    for (size_t i = 0; i < result.size(); ++i)
    {
        std::cout << result[i].number << " ";
    }

    std::cout << "\n";

    std::cout << "Time to process a range of " << deqSequence.size()
          << " elements with std::deque  : " << dequeUs << " us\n";
    std::cout << "Time to process a range of " << vecSequence.size()
          << " elements with std::vector : " << vectorUs << " us\n";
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

    if (!deqSequence.size())
        throw std::runtime_error("Error");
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

void fillPairs(const std::deque<Element>& sequence, std::deque<std::pair<Element, Element> >& pairs, Element& straggler)
{
    Element a, b;
    size_t count = 0;
    bool odd = false;

    for (size_t i = 0; i < sequence.size(); ++i)
    {
        if (i % 2 == 0)
        {
            a = sequence[i];
            odd = true;
        }
        else
        {
            odd = false;
            b = sequence[i];
            b.pair.push_back(count);
            a.pair.push_back(count);
            count++;
            pairs.push_back(std::make_pair(a, b));
        }
    }

    if (odd)
    {
        straggler = a;
        straggler.straggler = true;
        straggler.straggler = true;
        if (!straggler.pair.empty())
            straggler.pair.push_back(straggler.pair.back());
    }
}

void internSortPairs(std::deque<std::pair<Element, Element> >& pairs)
{
    for (size_t i = 0; i < pairs.size(); ++i)
    {
        if (pairs[i].second.number < pairs[i].first.number)
            std::swap(pairs[i].first, pairs[i].second);
    }
}

void extractLargerNums(const std::deque<std::pair<Element, Element> >& pairs, std::deque<Element>& largerNums)
{
    for (size_t i = 0; i < pairs.size(); ++i)
        largerNums.push_back(pairs[i].second);
}

std::deque<Element> convertPairsToSequence(const std::deque<std::pair<Element, Element> >& pairs)
{
    std::deque<Element> sequence;

    for (size_t i = 0; i < pairs.size(); ++i)
    {
        sequence.push_back(pairs[i].first);
        sequence.push_back(pairs[i].second);
    }

    return sequence;
}

void sortPairs(std::deque<std::pair<Element, Element> >& pairs, const std::deque<Element>& largerNums_sorted)
{
    std::deque<std::pair<Element, Element> > temp;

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

    Jacobsthal_numbers.push_back(0);
    Jacobsthal_numbers.push_back(1);

    for (size_t J = 2; J <= pairsCount || Jacobsthal_numbers[J-1] == Jacobsthal_numbers[J-2]; ++J)
        Jacobsthal_numbers.push_back(Jacobsthal_numbers[J-1] + 2 * Jacobsthal_numbers[J-2]);

    /*for (size_t i = 0; i < Jacobsthal_numbers.size(); ++i)
        std::cout << Jacobsthal_numbers[i] << " ";
    std::cout << "\n";*/

    return Jacobsthal_numbers;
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
    std::deque<Element>::iterator bound;

    for (size_t i = 0; i < insertionGroup.size(); ++i)
    {
        value = insertionGroup[i];
        bound = mainChain.end();

        //std::deque<Element>::iterator bound = std::find_if(mainChain.begin(), mainChain.end(), value.pair.back() == bound->pair.back());

        if (!value.straggler)
        {
            //if (value.pair.empty())
            //    throw std::runtime_error("Missing pair index");

            const unsigned int pairIndex = value.pair.back();
            bound = mainChain.begin();

            while (bound != mainChain.end() && (/*bound->pair.empty() ||*/ bound->pair.back() != pairIndex))
            {
                ++bound;
            }

            if (bound == mainChain.end())
                throw std::runtime_error("Error");
        }

        std::deque<Element>::iterator position = std::lower_bound(mainChain.begin(), bound, value, elementLess);
        mainChain.insert(position, value);
        /*for (size_t i = 0; i < mainChain.size(); ++i)
            std::cout << mainChain[i].number << " ";
        std::cout << "\n";*/
    }
}

void insertSmallerNums(std::deque<Element>& mainChain, std::deque<std::pair<Element, Element> >& pairs, Element straggler, const std::deque<unsigned int>& Jacobsthal_numbers)
{
    std::deque<Element> insertionGroup;
    //std::cout << Jacobsthal_numbers.size() << "\n";
    for (size_t i = 1; i < Jacobsthal_numbers.size(); ++i)
    {
        insertionGroup.clear();
        unsigned int maxIndex = Jacobsthal_numbers[i];
        unsigned int minIndex = Jacobsthal_numbers[i - 1];

        maxIndex = maxIndex > pairs.size() ? pairs.size() : maxIndex;
        //std::cout << minIndex << " : " << maxIndex << "\n";
        if (maxIndex == minIndex)
            continue;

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
    std::deque<std::pair<Element, Element> > pairs;
    Element straggler;
    straggler.number = 0;
    straggler.straggler = false;
    std::deque<Element> largerNums;
    std::deque<Element> largerNums_sorted;
    std::deque<Element> mainChain;

    fillPairs(deqSequence, pairs, straggler);
    internSortPairs(pairs);

    if (pairs.size() == 1)
    {
        std::deque<Element> result = convertPairsToSequence(pairs);
        if (straggler.straggler)
        {
            std::deque<Element>::iterator pos = std::lower_bound(result.begin(), result.end(), straggler, elementLess);
            result.insert(pos, straggler);
        }
        return result;
    }

    extractLargerNums(pairs, largerNums);
    largerNums_sorted = runSort(largerNums);
    removeIndexLayer(largerNums_sorted);
    sortPairs(pairs, largerNums_sorted);
    extractLargerNums(pairs, mainChain);

    std::deque<unsigned int> Jacobsthal_numbers = Jacobsthal_calc(pairs.size());

    insertSmallerNums(mainChain, pairs, straggler, Jacobsthal_numbers);

    return mainChain;
}

/* ============================== vector version ============================================= */

void fillPairs(const std::vector<Element>& sequence, std::vector<std::pair<Element, Element> >& pairs, Element& straggler)
{
    Element a, b;
    size_t count = 0;
    bool odd = false;

    for (size_t i = 0; i < sequence.size(); ++i)
    {
        if (i % 2 == 0)
        {
            a = sequence[i];
            odd = true;
        }
        else
        {
            odd = false;
            b = sequence[i];
            b.pair.push_back(count);
            a.pair.push_back(count);
            count++;
            pairs.push_back(std::make_pair(a, b));
        }
    }

    if (odd)
    {
        straggler = a;
        straggler.straggler = true;
        if (!straggler.pair.empty())
            straggler.pair.push_back(straggler.pair.back());
    }
}

void internSortPairs(std::vector<std::pair<Element, Element> >& pairs)
{
    for (size_t i = 0; i < pairs.size(); ++i)
    {
        if (pairs[i].second.number < pairs[i].first.number)
            std::swap(pairs[i].first, pairs[i].second);
    }
}

std::vector<Element> convertPairsToSequence(const std::vector<std::pair<Element, Element> >& pairs)
{
    std::vector<Element> sequence;

    for (size_t i = 0; i < pairs.size(); ++i)
    {
        sequence.push_back(pairs[i].first);
        sequence.push_back(pairs[i].second);
    }

    return sequence;
}

void extractLargerNums(const std::vector<std::pair<Element, Element> >& pairs, std::vector<Element>& largerNums)
{
    for (size_t i = 0; i < pairs.size(); ++i)
        largerNums.push_back(pairs[i].second);
}

void removeIndexLayer(std::vector<Element>& largerNums_sorted)
{
    for (size_t i = 0; i < largerNums_sorted.size(); ++i)
        largerNums_sorted[i].pair.pop_back();
}

void sortPairs(std::vector<std::pair<Element, Element> >& pairs, const std::vector<Element>& largerNums_sorted)
{
    std::vector<std::pair<Element, Element> > temp;

    for (size_t i = 0; i < largerNums_sorted.size(); ++i)
    {
        unsigned int pair_index = largerNums_sorted[i].pair.back();
        temp.push_back(pairs[pair_index]);
    }

    pairs.clear();
    pairs = temp;
}

std::vector<unsigned int> Jacobsthal_calc(size_t pairsCount, char* dummy_ptr)
{
    (void)dummy_ptr;
    std::vector<unsigned int> Jacobsthal_numbers;

    Jacobsthal_numbers.push_back(0);
    Jacobsthal_numbers.push_back(1);

    for (size_t J = 2; J <= pairsCount || Jacobsthal_numbers[J-1] == Jacobsthal_numbers[J-2]; ++J)
        Jacobsthal_numbers.push_back(Jacobsthal_numbers[J-1] + 2 * Jacobsthal_numbers[J-2]);

    /*for (size_t i = 0; i < Jacobsthal_numbers.size(); ++i)
        std::cout << Jacobsthal_numbers[i] << " ";
    std::cout << "\n";*/

    return Jacobsthal_numbers;
}

void binarySort(std::vector<Element>& mainChain, const std::vector<Element>& insertionGroup)
{
    Element value;
    std::vector<Element>::iterator bound;

    for (size_t i = 0; i < insertionGroup.size(); ++i)
    {
        value = insertionGroup[i];
        bound = mainChain.end();

        //std::vector<Element>::iterator bound = std::find_if(mainChain.begin(), mainChain.end(), value.pair.back() == bound->pair.back());

        if (!value.straggler)
        {
            //if (value.pair.empty())
            //    throw std::runtime_error("Missing pair index");

            const unsigned int pairIndex = value.pair.back();
            bound = mainChain.begin();

            while (bound != mainChain.end() && (/*bound->pair.empty() ||*/ bound->pair.back() != pairIndex))
            {
                ++bound;
            }

            if (bound == mainChain.end())
                throw std::runtime_error("Error");
        }

        std::vector<Element>::iterator position = std::lower_bound(mainChain.begin(), bound, value, elementLess);
        mainChain.insert(position, value);
        /*for (size_t i = 0; i < mainChain.size(); ++i)
            std::cout << mainChain[i].number << " ";
        std::cout << "\n";*/
    }
}

void insertSmallerNums(std::vector<Element>& mainChain, std::vector<std::pair<Element, Element> >& pairs, Element straggler, const std::vector<unsigned int>& Jacobsthal_numbers)
{
    std::vector<Element> insertionGroup;
    //std::cout << Jacobsthal_numbers.size() << "\n";
    for (size_t i = 1; i < Jacobsthal_numbers.size(); ++i)
    {
        insertionGroup.clear();
        unsigned int maxIndex = Jacobsthal_numbers[i];
        unsigned int minIndex = Jacobsthal_numbers[i - 1];

        maxIndex = maxIndex > pairs.size() ? pairs.size() : maxIndex;
        //std::cout << minIndex << " : " << maxIndex << "\n";
        if (maxIndex == minIndex)
            continue;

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

std::vector<Element> PmergeMe::runSort(const std::vector<Element>& vecSequence)
{
    std::vector<std::pair<Element, Element> > pairs;
    Element straggler;
    straggler.number = 0;
    straggler.straggler = false;
    std::vector<Element> largerNums;
    std::vector<Element> largerNums_sorted;
    std::vector<Element> mainChain;

    fillPairs(vecSequence, pairs, straggler);
    internSortPairs(pairs);

    if (pairs.size() == 1)
    {
        std::vector<Element> result = convertPairsToSequence(pairs);
        if (straggler.straggler)
        {
            std::vector<Element>::iterator pos = std::lower_bound(result.begin(), result.end(), straggler, elementLess);
            result.insert(pos, straggler);
        }
        return result;
    }

    extractLargerNums(pairs, largerNums);
    largerNums_sorted = runSort(largerNums);
    removeIndexLayer(largerNums_sorted);
    sortPairs(pairs, largerNums_sorted);
    extractLargerNums(pairs, mainChain);

    std::vector<unsigned int> Jacobsthal_numbers = Jacobsthal_calc(pairs.size(), NULL);

    insertSmallerNums(mainChain, pairs, straggler, Jacobsthal_numbers);

    return mainChain;
}

