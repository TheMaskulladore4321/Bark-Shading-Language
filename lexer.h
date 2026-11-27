#pragma once
#include <string_view>
#include <vector>
#include "token.h"

class Tokenizer {
    std::string_view src;
    std::size_t pos = 0, line = 1, column = 1;
    bool isAtEnd() const;
    char peek(std::size_t offset = 0) const;
    char advance();
    bool isAlpha(char c) const;
    bool isAlphaNumeric(char c) const;
    void skipTrivia();
public:
    explicit Tokenizer(std::string_view source);
    std::vector<Token> Tokenize();
};
