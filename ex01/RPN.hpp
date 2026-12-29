#pragma once

#include <string>
#include <stack>
#include <list>

class RPN {
    public:
        RPN(std::string expression);
        RPN(const RPN& source);
        RPN& operator=(const RPN& source);
        ~RPN();

        void processInput();
        
    private:
        std::string expression;
        std::stack<int, std::list<int> > pstack;

        void calculateOperation(char operand);
};