#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <utility>
#include <functional>
#include <cmath>
#include "utils.hpp"
#include <algorithm>


struct ExprFunction {
    int argc;
    std::function<double(const std::vector<double>&)> func;
};

enum class TokenType {
    NUMBER,
    OPERATOR,
    LPAREN,
    RPAREN,
    FUNCTION,
    COMMA,
    IDENT
};

struct Token {
    TokenType type;
    std::string value;
    
    Token(TokenType t, std::string v) : type(t), value(std::move(v)) {}
};


class Parser {
private:
    std::string expr;
    int pos;
    int length;

    std::unordered_map<std::string, int> PRIORITY = {
        {"+", 1}, {"-", 1},
        {"*", 2}, {"/", 2},
        {"^", 3}
    };
    std::unordered_map<std::string, char> DIRECTION = {
        {"+", 'L'}, {"-", 'L'}, {"*", 'L'}, {"/", 'L'},
        {"^", 'R'}
    };
    
    // std::unordered_map<std::string, ExprFunction> funcs = {
    //         {"sin", {1, [](const std::vector<double>& args) -> double {return std::sin(args[0]);}}}
    // };
    std::unordered_map<std::string, ExprFunction> funcs;

    Token readNumber() {
        int start = pos;
        bool dot = false;

        while (pos < length && isDigit(expr[pos])) {
            pos++;
        }
        if (pos < length && expr[pos] == '.') {
            if (dot) {
                error = "Error: several dots in one number at position " + std::to_string(pos);
                return Token(TokenType::NUMBER, "228");
            }
            dot = true;
            pos++;
            while (pos < length && isDigit(expr[pos])) {
                pos++;
            }
        }
        std::string value = expr.substr(start, pos - start);
        return Token(TokenType::NUMBER, value);
    }

    Token readWord() {
        int start = pos;
        pos++;
        while (pos < length && (isName(expr[pos]) || isDigit(expr[pos]) || expr[pos] == '_')) {
            pos++;
        }
        std::string word = expr.substr(start, pos - start);
        return Token(funcs.count(word) ? TokenType::FUNCTION: TokenType::IDENT, word);
    }
public:
    std::string error = "";
    Parser(std::unordered_map<std::string, ExprFunction>& fs) {funcs = fs;}
    std::vector<Token> tokenize(const std::string expression) {
        expr = expression;
        pos = 0;
        length = expression.length();
        std::vector<Token> tokens;
        char ch;
        while (pos < length) {
            ch = expr[pos];
            if (ch == ' ') {pos++; continue;}
            else if (isDigit(ch)) {
                tokens.push_back(readNumber());
            } else if (isName(ch) || expr[pos] == '_') {
                tokens.push_back(readWord());            
            } else if (PRIORITY.count(std::string{ch})) {
                tokens.push_back(Token(TokenType::OPERATOR, std::string{ch}));
                pos++;
            } else if (ch == '(') {
                tokens.push_back(Token(TokenType::LPAREN, "("));
                pos++;
            } else if (ch == ')') {
                tokens.push_back(Token(TokenType::RPAREN, ")"));
                pos++;
            } else if (ch == ',') {
                tokens.push_back(Token(TokenType::COMMA, ","));
                pos++;
            } else {
                error = "Error: Invalid char at position " + std::to_string(pos);
                return std::vector<Token>{};
            }
        }
        return tokens;
    }
    
    std::vector<Token> parse(const std::vector<Token>& tokens) {
        std::vector<Token> rpn;
        std::vector<Token> op_stack;
        for (const Token& t: tokens) {
            switch (t.type) {
                case TokenType::NUMBER:
                    rpn.push_back(t);
                    break;
                case TokenType::OPERATOR:
                    while (op_stack.size() && op_stack.back().type != TokenType::LPAREN && op_stack.back().type != TokenType::RPAREN) {
                        if (PRIORITY[op_stack.back().value] > PRIORITY[t.value] ||
                        (PRIORITY[op_stack.back().value] == PRIORITY[t.value] && DIRECTION[t.value] == 'L') ) {
                            rpn.push_back(op_stack.back());
                            op_stack.pop_back();
                        } else break;
                    }
                    op_stack.push_back(t);
                    break;
                case TokenType::LPAREN:
                        op_stack.push_back(t);
                        break;
                case TokenType::RPAREN:
                        while (op_stack.size() && op_stack.back().type != TokenType::LPAREN) {
                            rpn.push_back(op_stack.back());
                            op_stack.pop_back();
                        }
                        if (op_stack.size() && op_stack.back().type == TokenType::LPAREN) {
                            op_stack.pop_back();
                            if (op_stack.size() && op_stack.back().type == TokenType::FUNCTION) {
                                rpn.push_back(op_stack.back());
                                op_stack.pop_back();
                            }
                        } else {
                            error = "Error: parents mismatch at position " + std::to_string(pos);
                            return std::vector<Token>{};
                        }
                    break;
                case TokenType::FUNCTION:
                    op_stack.push_back(t);
                    break;
                case TokenType::COMMA:
                    while (op_stack.size() && op_stack.back().type != TokenType::LPAREN) {
                        rpn.push_back(op_stack.back());
                        op_stack.pop_back();
                    }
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
        double res, n2, n1;
        for (const Token& el: parsed) {
            switch (el.type) {
                case TokenType::NUMBER:
                    try {
                        stack.push_back(std::stod(el.value));
                    }
                    catch (const std::invalid_argument&) {
                        error = "Invalid value: " + el.value;
                        return 0.0;
                    }
                    break;
                case TokenType::OPERATOR:
                    n2 = (double)stack.back();
                    stack.pop_back();
                    n1 = (double)stack.back();
                    stack.pop_back();
                    if (el.value == "+") {
                        res = n1 + n2;
                    } else if (el.value == "-") {
                        res = n1 - n2;
                    } else if (el.value == "*") {
                        res = n1 * n2;
                    } else if (el.value == "/") {
                        res = n1 / n2;
                    }
                    stack.push_back(res);
                    break;
                case TokenType::FUNCTION:
                    std::vector<double> args;
                    for (int i = 0; i < funcs[el.value].argc; i++) {
                        args.push_back((double)stack.back());
                        stack.pop_back();
                    }
                    std::reverse(args.begin(), args.end());
                    res = funcs[el.value].func(args);
                    stack.push_back(res);
                    break;
            }
        }
        if (stack.size() != 1) {
            error = "Error: stack length isn't 1 after evaluation: " + std::to_string(stack.size());
            return 0.0;
        }
        return stack.back();
    }
    
    
    std::string tokenTypeToString(TokenType type) {
        switch (type) {
            case TokenType::NUMBER:     return "NUMBER";
            case TokenType::FUNCTION:   return "FUNCTION";
            case TokenType::IDENT:      return "IDENT";
            case TokenType::OPERATOR:   return "OPERATOR";
            case TokenType::LPAREN:     return "LPAREN";
            case TokenType::RPAREN:     return "RPAREN";
            case TokenType::COMMA:      return "COMMA";
            default:                    return "UNKNOWN";
        }
    }
};
