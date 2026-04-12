#include <string>
#include <vector>
#include "parser.hpp"

void getYXfromIdent(const std::string ident, int &y, int &x) {
    int pos = 0;

    while (pos < ident.length() && isName(ident[pos])) {
        pos++;
    }

    x = AZToDec(ident.substr(0, pos));
    int start = pos;
    while (pos < ident.length() && isDigit(ident[pos])) {
        pos++;
    }
    
    if (pos != ident.length()) {
        x = -1;
        return;
    }
    y = std::stoi(ident.substr(start, pos));
}

int main() {
    // std::unordered_map<std::string, ExprFunction> funcs = {
    //     {"sin", {1, [](const std::vector<double>& args) -> double {return std::sin(args[0]);}}},
    //     {"max", {2, [](const std::vector<double>& args) -> double {return std::max(args[0], args[1]);}}}
    // };
    // Parser parser(funcs);
    // std::string expression = "5 * sin(x)";
    // auto tokens = parser.tokenize(expression);
    // for (Token& t: tokens) {
    //     if (t.type == TokenType::IDENT) {
    //         t.type = TokenType::NUMBER;
    //         t.value = "1";
    //     }
    // }
    // std::cout << "Tokens:\n";
    // for (const auto& token : tokens) {
    //     std::cout << parser.tokenTypeToString(token.type) 
    //              << " : '" << token.value << "'\n";
    // }
    // auto parsed = parser.parse(tokens);
    // std::cout << "Parsed:\n";
    // for (const auto& p : parsed) {
    //     std::cout << parser.tokenTypeToString(p.type) 
    //              << " : '" << p.value << "'\n";
    // }
    // double res = parser.evaluate(parsed);
    // if (parser.error.length()) {
    //     std::cout << parser.error;
    // } else {
    //     std::cout << res << "\n";
    // }

    int _y, _x;
    getYXfromIdent("B6", _y, _x);
    std::cout << _y << " " << _x << "\n";
    return 0;
}
