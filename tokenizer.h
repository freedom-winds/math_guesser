#pragma once
#include <string>
#include <vector>

enum class TokenType {
    NUMBER,
    IDENTIFIER,
    OPERATOR_PLUS,
    OPERATOR_MINUS,
    OPERATOR_MUL,
    OPERATOR_DIV,
    PAREN_LEFT,
    PAREN_RIGHT,
    UNKNOWN
};

struct Token {
    TokenType type;
    std::string value;
};

class Tokenizer {
public:
    std::vector<Token> tokenize(const std::string& input);
}; #pragma once
