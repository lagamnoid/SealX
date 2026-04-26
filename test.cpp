#include <string>
#include <vector>
#include "parser.hpp"
#include "utils.hpp"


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

int cellPos(int x, const std::vector<int> widths) {
    // return 20;
    int loh;
    for (int i = 0; i < x; i++) {
        loh += widths[i];
    }
    return loh;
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
    // return 0;

    // int _y, _x;
    // getYXfromIdent("B6", _y, _x);
    // std::cout << _y << " " << _x << "\n";
    // return 0;

    // std::string a = "0.01000";
    // std::cout << normalizeNumber(a) << "\n";
    // return 0;
    // std::vector<int> widths = {10, 15, 20, 10};
    // std::cout << cellPos(2, widths);
    // std::vector<std::vector<std::string>> data;
    // loadCSV("loh.csv", data);
    // for (auto& el: data) {
    //     for (auto& el2: el) {
    //         std::cout << el2 << " ";
    //     }
    //     std::cout << "\n";
    // }
    // return 0;
    std::vector<std::vector<std::string>> data = {{"hello", "lohman","autismus"}, {"abobusina", "lag", "lagamnoid", "horse"}};
    saveCSV("loh.csv", data);
    return 0;
}
