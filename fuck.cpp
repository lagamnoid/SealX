#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>


enum TokenType {
    NUMBER,
    OPERATOR,
    PAREN
};


std::unordered_map<char, int> PRIORITY = {
    {'+', 1}, {'-', 1},
    {'*', 2}, {'/', 2},
    {'^', 3}
};

std::unordered_map<char, char> DIRECTION = {
    {'+', 'L'}, {'-', 'L'}, {'*', 'L'}, {'/', 'L'},
    {'^', 'R'}
};


struct Token {
    enum TokenType type;
    int value;
};


std::vector<Token> parse(const std::vector<Token>& tokens) {
    std::vector<Token> rpn;
    std::vector<Token> op_stack;
    for (const Token& t: tokens) {
        switch (t.type) {
            case NUMBER:
                rpn.push_back(t);
                break;
            case OPERATOR:
                while (op_stack.size() && op_stack.back().type != PAREN) {
                    if (PRIORITY[op_stack.back().value] > PRIORITY[t.value] ||
                    (PRIORITY[op_stack.back().value] == PRIORITY[t.value] && DIRECTION[t.value] == 'L')) {
                        rpn.push_back(op_stack.back());
                        op_stack.pop_back();
                    } else break;
                }
                op_stack.push_back(t);
                break;
            case PAREN:
                if (t.value == '(') {
                    op_stack.push_back(t);
                } else {
                    while (op_stack.size() && op_stack.back().value != '(') {
                        rpn.push_back(op_stack.back());
                        op_stack.pop_back();
                    }
                    if (op_stack.size() && op_stack.back().value == '(') {
                        op_stack.pop_back();
                    } else {
                        std::cout << "Autism: parents mismatch\n";
                    }
                }
                break;
        }
    }
    while (op_stack.size()) {
        rpn.push_back(op_stack.back());
        op_stack.pop_back();
    }
    return rpn;
}

double evaluate(const std::vector<Token> parsed) {
    std::vector<double> stack;
    for (const Token& el: parsed) {
        if (el.type == NUMBER) {
            stack.push_back(el.value);
        } else if (el.type == OPERATOR) {
            double n2 = (double)stack.back();
            stack.pop_back();
            double n1 = (double)stack.back();
            stack.pop_back();
            double res;
            switch ((char)el.value) {
                case '+':
                    res = n1 + n2;
                    break;
                case '-':
                    res = n1 - n2;
                    break;
                case '*':
                    res = n1 * n2;
                    break;
                case '/':
                    res = n1 / n2;
                    break;
            }
            stack.push_back(res);
        }
    }
    if (stack.size() != 1) {
        std::cout << "Autism: stack length isn't 1 after evaluation\n";
        return 0.0;
    }
    return stack.back();
}


int main() {
    // std::vector<Token> tokens = {{NUMBER, 2}, {OPERATOR, '+'}, {NUMBER, 3}};
    std::vector<Token> tokens = {{NUMBER, 1}, {OPERATOR, '+'},
                                 {NUMBER, 5}, {OPERATOR, '*'},
                                 {PAREN, '('}, {NUMBER, 7},
                                 {OPERATOR, '-'}, {NUMBER, 3},
                                 {PAREN, ')'}};
    std::vector<Token> parsed = parse(tokens);
    // for (const auto& el: parsed) {
    //     std::cout << "(";
    //     if (el.type == 0) {
    //         std::cout << "NUMBER";
    //         std::cout << " " << el.value << "), ";
    //     } else if (el.type == 1) {
    //         std::cout << "OPERATOR";
    //         std::cout << " " << (char)el.value << "), ";
    //     } else if (el.type == 2) {
    //         std::cout << "PAREN";
    //         std::cout << " " << (char)el.value << "), ";
    //     }
    // }
    double result = evaluate(parsed);
    std::cout << result;
    std::cout << "\n";
    return 0;
}