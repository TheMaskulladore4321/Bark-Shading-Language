#pragma once
<<<<<<< HEAD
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
=======

#include <vector>
#include <string_view>

#include "token.h"

class Tokenizer
{
private:
    std::string_view src;
    size_t pos = 0;

    bool isAtEnd() const;
    char peek() const;
    char advance();
    bool isAlpha(char c);
    bool isAlphaNumeric(char c);

public:
    Tokenizer(std::string_view source);
    std::vector<Token> Tokenize();
};
>>>>>>> add65a64fca3939c5e276727d42440640e4d747a
