#include <iostream>
#include <vector>
#include <string>
#include <regex>
#include <utility>

// Token type enumeration
enum class TokenType {
    NUMBER,
    FUNCTION,
    IDENT,
    OPERATOR,
    LPAREN,
    RPAREN,
    COMMA,
    WHITESPACE
};

// Token structure
struct Token {
    TokenType type;
    std::string value;
    
    Token(TokenType t, std::string v) : type(t), value(std::move(v)) {}
};

// Token patterns with their corresponding regex and type
struct TokenPattern {
    TokenType type;
    std::regex pattern;
    
    TokenPattern(TokenType t, const std::string& p) 
        : type(t), pattern(p) {}
};

class Lexer {
private:
    std::vector<TokenPattern> patterns;
    
public:
    Lexer() {
        // Initialize patterns in order of precedence
        patterns.emplace_back(TokenType::NUMBER,    R"(\d+(\.\d*)?([eE][+-]?\d+)?)");
        patterns.emplace_back(TokenType::FUNCTION,  R"(sin|cos|tan|log|sqrt|abs)");
        patterns.emplace_back(TokenType::IDENT,     R"([a-zA-Z_][a-zA-Z0-9_]*)");
        patterns.emplace_back(TokenType::OPERATOR,  R"([+\-*/^])");
        patterns.emplace_back(TokenType::LPAREN,    R"(\()");
        patterns.emplace_back(TokenType::RPAREN,    R"(\))");
        patterns.emplace_back(TokenType::COMMA,     R"(,)");
        patterns.emplace_back(TokenType::WHITESPACE, R"(\s+)");
    }
    
    std::vector<Token> tokenize(const std::string& expr) {
        std::vector<Token> tokens;
        size_t pos = 0;
        
        while (pos < expr.length()) {
            bool matched = false;
            std::smatch match;
            
            // Try each pattern in order
            for (const auto& pattern : patterns) {
                std::string remaining = expr.substr(pos);
                
                if (std::regex_search(remaining, match, pattern.pattern,
                                     std::regex_constants::match_continuous)) {
                    std::string text = match.str();
                    
                    // Skip whitespace
                    if (pattern.type != TokenType::WHITESPACE) {
                        tokens.emplace_back(pattern.type, text);
                    }
                    
                    pos += text.length();
                    matched = true;
                    break;
                }
            }
            
            if (!matched) {
                throw std::runtime_error("Invalid character at position " + 
                                       std::to_string(pos));
            }
        }
        
        return tokens;
    }
};

// Helper function to convert TokenType to string (for debugging)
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

// Example usage
int main() {
    Lexer lexer;
    std::string expression = "3 + 4.5 * sin(x)";
    
    try {
        auto tokens = lexer.tokenize(expression);
        
        std::cout << "Tokens:\n";
        for (const auto& token : tokens) {
            std::cout << tokenTypeToString(token.type) 
                     << " : '" << token.value << "'\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    
    return 0;
}