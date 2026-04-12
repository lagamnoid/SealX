#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <regex>
#include <utility>
#include <functional>
#include <cmath>
#include "utils.hpp"




std::unordered_map<std::string, int> PRIORITY = {
    {"+", 1}, {"-", 1},
    {"*", 2}, {"/", 2},
    {"^", 3}
};
 
std::unordered_map<std::string, char> DIRECTION = {
    {"+", 'L'}, {"-", 'L'}, {"*", 'L'}, {"/", 'L'},
    {"^", 'R'}
};


struct ExprFunction {
    int argc;
    std::function<double(const std::vector<double>&)> func;
};


std::unordered_map<std::string, ExprFunction> funcs = {
        {"sin", {1, [](const std::vector<double>& args) -> double {return std::sin(args[0]);}}}
};


enum class TokenType {
    NUMBER,
    OPERATOR,
    LPAREN,
    RPAREN,
    FUNCTION,
    COMMA,
    WHITESPACE,
    IDENT
};


struct Token {
    TokenType type;
    std::string value;
    
    Token(TokenType t, std::string v) : type(t), value(std::move(v)) {}
};


struct TokenPattern {
    TokenType type;
    std::regex pattern;
    
    TokenPattern(TokenType t, const std::string& p): type(t), pattern(p) {}
};

class Lexer {
private:
    std::string expr;
    int pos;
    int length;
    Token readNumber() {
        int start = pos;
        bool dot = false;

        while (pos < length && isDigit(expr[pos])) {
            pos++;
        }
        if (pos < length && expr[pos] == '.') {
            if (dot) {
                std::cout << "Autism: several dots in one number at " << pos << "\n";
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
        while (pos < length && (isName(expr[pos]) || isDigit(expr[pos]))) {
            pos++;
        }
        std::string word = expr.substr(start, pos - start);
        return Token(funcs.count(word) ? TokenType::FUNCTION: TokenType::IDENT, word);
    }
public:
    Lexer() {}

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
            } else if (isName(ch)) {
                tokens.push_back(readWord());            
            } else if (PRIORITY.count(std::string{ch})) {
                tokens.push_back(Token(TokenType::OPERATOR, std::string{ch}));
                pos++;
            } else if (ch == '(') {
                tokens.push_back(Token(TokenType::LPAREN, "("));
                pos++;
            } else if (ch == ')') {
                tokens.push_back(Token(TokenType::LPAREN, ")"));
                pos++;
            } else {
                std::cout << "Autism: invalid char at " << pos << "\n";
            }
        }
        return tokens;
    }


};


// class Lexer {
// private:
//     std::vector<TokenPattern> patterns;
    
// public:
//     Lexer() {
//         patterns.emplace_back(TokenType::NUMBER,    R"(\d+(\.\d*)?([eE][+-]?\d+)?)");
//         patterns.emplace_back(TokenType::IDENT,     R"([a-zA-Z_][a-zA-Z0-9_]*)");
//         patterns.emplace_back(TokenType::OPERATOR,  R"([+\-*/^])");
//         patterns.emplace_back(TokenType::LPAREN,    R"(\()");
//         patterns.emplace_back(TokenType::RPAREN,    R"(\))");
//         patterns.emplace_back(TokenType::COMMA,     R"(,)");
//         patterns.emplace_back(TokenType::WHITESPACE, R"(\s+)");
//     }
    
//     std::vector<Token> tokenize(const std::string& expr) {
//         std::vector<Token> tokens;
//         size_t pos = 0;
        
//         while (pos < expr.length()) {
//             bool matched = false;
//             std::smatch match;
            
//             for (const auto& pattern : patterns) {
//                 std::string remaining = expr.substr(pos);
                
//                 if (std::regex_search(remaining, match, pattern.pattern,
//                                      std::regex_constants::match_continuous)) {
//                     std::string text = match.str();
                    
//                     if (pattern.type != TokenType::WHITESPACE) {
//                         tokens.emplace_back(pattern.type, text);
//                     }
                    
//                     pos += text.length();
//                     matched = true;
//                     break;
//                 }
//             }
            
//             if (!matched) {
//                 throw std::runtime_error("Invalid character at position " + 
//                                        std::to_string(pos));
//             }
//         }
//         for (auto t: tokens) {
//             if (t.type == TokenType::IDENT && funcs.count(t.value)) {
//                 t.type = TokenType::FUNCTION;
//             }
//         }
//         return tokens;
//     }
// };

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
                        std::cout << "Autism: parents mismatch\n";
                    }
                break;
            case TokenType::FUNCTION:
                op_stack.push_back(t);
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
    double res, n2, n1;
    for (const Token& el: parsed) {
        switch (el.type) {
            case TokenType::NUMBER:
                stack.push_back(std::stod(el.value));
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
                res = funcs[el.value].func(args);
                stack.push_back(res);
                break;
        }
    }
    if (stack.size() != 1) {
        std::cout << "Autism: stack length isn't 1 after evaluation: " << stack.size() << "\n";
        for (const auto& s : stack) {
            std::cout << s << "\n";
        }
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
        case TokenType::WHITESPACE: return "WHITESPACE";
        default:                    return "UNKNOWN";
    }
}


// int main() {
//     Lexer lexer;
//     // auto tokens = lexer.tokenize("2 + 3");
//     // std::vector<Token> tokens = {{NUMBER, 2}, {OPERATOR, '+'}, {NUMBER, 3}};
//     std::vector<Token> tokens = {{TokenType::NUMBER, "1"}, {TokenType::OPERATOR, "+"},
//                                  {TokenType::NUMBER, "5"}, {TokenType::OPERATOR, '*'},
//                                  {TokenType::LPAREN, "("}, {TokenType::NUMBER, "7"},
//                                  {TokenType::OPERATOR, "-"}, {TokenType::NUMBER, "3"},
//                                  {TokenType::RPAREN, ")"}};
//     std::vector<Token> parsed = parse(tokens);
//     // for (const auto& el: parsed) {
//     //     std::cout << "(";
//     //     if (el.type == 0) {
//     //         std::cout << "NUMBER";
//     //         std::cout << " " << el.value << "), ";
//     //     } else if (el.type == 1) {
//     //         std::cout << "OPERATOR";
//     //         std::cout << " " << (char)el.value << "), ";
//     //     } else if (el.type == 2) {
//     //         std::cout << "PAREN";
//     //         std::cout << " " << (char)el.value << "), ";
//     //     }
//     // }
//     double result = evaluate(parsed);
//     std::cout << result;
//     std::cout << "\n";
//     return 0;
// }


int main() {
    Lexer lexer;
    std::string expression = "3 + 4.5 * sin(5)";
    // std::string expression = "1+5*(7-3)";
    try {
        auto tokens = lexer.tokenize(expression);
        std::cout << "Tokens:\n";
        for (const auto& token : tokens) {
            std::cout << tokenTypeToString(token.type) 
                     << " : '" << token.value << "'\n";
        }
        auto parsed = parse(tokens);
        std::cout << "Parsed:\n";
        for (const auto& p : parsed) {
            std::cout << tokenTypeToString(p.type) 
                     << " : '" << p.value << "'\n";
        }
        double result = evaluate(parsed);
        std::cout << "Result: " << result << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    
    return 0;
}
// int main() {
//     Lexer lexer;
//     auto tokens = lexer.tokenize("3 + 4.5 * sin(x)");
//     std::cout << "Tokens:\n";
//     for (const auto& token : tokens) {
//     std::cout << tokenTypeToString(token.type) 
//                 << " : '" << token.value << "'\n";
//     }
//     // std::cout << funcs["sin"].func(std::vector<double>{90});
//     return 0;
// }