#include "RPN.hpp"
#include <cctype>
#include <stdexcept>
#include <limits>
#include <iostream>

RPN::RPN(std::string expression)
:   expression(expression)
{}

RPN::RPN(const RPN& source)
:   expression(source.expression),
    pstack(source.pstack)
{}

RPN& RPN::operator=(const RPN& source)
{
    if (this == &source)
        return *this;

    expression = source.expression;
    pstack = source.pstack;
    
    return *this;
}

RPN::~RPN()
{}

bool isoperand(char ch)
{
    if (ch == '+' || ch == '-' || ch == '*' || ch == '/')
        return true;
    return false;
}

void RPN::processInput()
{
    bool spaceExpected = false;
    
    for (size_t i = 0; i < expression.size(); ++i)
    {
        char ch = expression[i];

        if (ch == ' ')
        {
            spaceExpected = false;
            continue;
        }
        
        if (spaceExpected && ch != ' ')
            throw std::runtime_error("Error");

        if (std::isdigit(static_cast<unsigned char>(ch)))
        {
            pstack.push(ch - '0');
            spaceExpected = true;
            continue;
        }

        if (isoperand(ch))
        {
            calculateOperation(ch);
            spaceExpected = true;
            continue;
        }

        throw std::runtime_error("Error");
    }

    if (pstack.size() != 1)
        throw std::runtime_error("Error");

    std::cout << pstack.top() << "\n";
}

bool willOverflow(int a, int b, char op)
{
    switch (op)
    {
        case '+':
            return (b > 0 && a > std::numeric_limits<int>::max() - b) || (b < 0 && a < std::numeric_limits<int>::min() - b);
        case '-':
            return (b > 0 && a < std::numeric_limits<int>::min() + b) || (b < 0 && a > std::numeric_limits<int>::max() + b);
        case '*':
        {
            if (a == 0 || b == 0)
                return false;
            if (a == -1)
                return b == std::numeric_limits<int>::min();
            if (b == -1)
                return a == std::numeric_limits<int>::min();
            if (a > 0)
            {
                if (b > 0)
                    return a > std::numeric_limits<int>::max() / b;
                return b < std::numeric_limits<int>::min() / a;
            }
            if (b > 0)
                return a < std::numeric_limits<int>::min() / b;
            return a < std::numeric_limits<int>::max() / b;
        }
        case '/':
        {
            if (b == 0)
                throw std::runtime_error("Error: division by zero");
            return a == std::numeric_limits<int>::min() && b == -1;
        }
    }
    
    return false;
}

void RPN::calculateOperation(char operand)
{
    int digit1, digit2, result;

    if (pstack.size() < 2)
        throw std::runtime_error("Error");

    digit2 = pstack.top();
    pstack.pop();
    digit1 = pstack.top();
    pstack.pop();

    if (willOverflow(digit1, digit2, operand))
        throw std::runtime_error("Error: overflow");

    switch (operand)
    {
        case '+':
        {
            result = digit1 + digit2;
            break;
        }
        case '-':
        {
            result = digit1 - digit2;
            break;
        }
        case '*':
        {
            result = digit1 * digit2;
            break;
        }
        case '/':
        {
            result = digit1 / digit2;
            break;
        }
    }

    pstack.push(result);
}