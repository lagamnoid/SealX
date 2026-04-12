#include <string>
#include <vector>
#include "parser.hpp"


int main() {
    std::unordered_map<std::string, ExprFunction> funcs = {
        {"sin", {1, [](const std::vector<double>& args) -> double {return std::sin(args[0]);}}},
        {"max", {2, [](const std::vector<double>& args) -> double {return std::max(args[0], args[1]);}}}
    };
    Parser parser(funcs);
    std::string expression = "2 + max(3 * 4, 10 / 2)";
    auto tokens = parser.tokenize(expression);
    std::cout << "Tokens:\n";
    for (const auto& token : tokens) {
        std::cout << parser.tokenTypeToString(token.type) 
                 << " : '" << token.value << "'\n";
    }
    auto parsed = parser.parse(tokens);
    std::cout << "Parsed:\n";
    for (const auto& p : parsed) {
        std::cout << parser.tokenTypeToString(p.type) 
                 << " : '" << p.value << "'\n";
    }
    double res = parser.evaluate(parsed);
    if (parser.error.length()) {
        std::cout << parser.error;
    } else {
        std::cout << res << "\n";
    }
    return 0;
}
