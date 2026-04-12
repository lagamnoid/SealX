#include <string>
#include <vector>
#include "parser.hpp"


int main() {
    std::unordered_map<std::string, ExprFunction> funcs = {
        {"sin", {1, [](const std::vector<double>& args) -> double {return std::sin(args[0]);}}}
    };
    Parser parser(funcs);
    std::string expression = "asdjian*aaaa%1";
    auto tokens = parser.tokenize(expression);
    auto parsed = parser.parse(tokens);
    double res = parser.evaluate(parsed);
    if (parser.error.length()) {
        std::cout << parser.error;
    } else {
        std::cout << res << "\n";
    }
    return 0;
}
