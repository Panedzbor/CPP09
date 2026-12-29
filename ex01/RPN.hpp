#pragma once

#include <string>
#include <stack>

class RPN {
    public:
        RPN(std::string expression);
        RPN(const RPN& source);
        RPN& operator=(const RPN& source);
        ~RPN();

        void processInput();
        
    private:
        std::string expression;
        std::stack<int> pstack;

        void calculateOperation(char operand);
};