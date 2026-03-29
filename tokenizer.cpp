#include "tokenizer.h"
#include <regex>
#include <iostream>

std::vector<Token> Tokenizer::tokenize(const std::string& input) {
    std::vector<Token> tokens;
    // Regex to match numbers, identifiers, and single-character operators
    const std::regex token_regex(R"(\d+(\.\d+)?|[a-zA-Z_][a-zA-Z0-9_]*|[\+\-\*\/\(\)])");

    auto words_begin = std::sregex_iterator(input.begin(), input.end(), token_regex);
    auto words_end = std::sregex_iterator();

    for (std::sregex_iterator i = words_begin; i != words_end; ++i) {
        std::smatch match = *i;
        std::string match_str = match.str();
        Token token;
        token.value = match_str;

        if (std::regex_match(match_str, std::regex(R"(\d+(\.\d+)?)"))) {
            token.type = TokenType::NUMBER;
        }
        else if (std::regex_match(match_str, std::regex(R"([a-zA-Z_][a-zA-Z0-9_]*)"))) {
            token.type = TokenType::IDENTIFIER;
        }
        else if (match_str == "+") {
            token.type = TokenType::OPERATOR_PLUS;
        }
        else if (match_str == "-") {
            token.type = TokenType::OPERATOR_MINUS;
        }
        else if (match_str == "*") {
            token.type = TokenType::OPERATOR_MUL;
        }
        else if (match_str == "/") {
            token.type = TokenType::OPERATOR_DIV;
        }
        else if (match_str == "(") {
            token.type = TokenType::PAREN_LEFT;
        }
        else if (match_str == ")") {
            token.type = TokenType::PAREN_RIGHT;
        }
        else {
            token.type = TokenType::UNKNOWN;
        }
        tokens.push_back(token);
    }

    return tokens;
}