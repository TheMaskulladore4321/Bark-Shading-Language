<<<<<<< HEAD
#include "lexer.h"
#include <cctype>
#include <stdexcept>

Tokenizer::Tokenizer(std::string_view source) : src(source) {}
bool Tokenizer::isAtEnd() const { return pos >= src.size(); }
char Tokenizer::peek(std::size_t n) const { return pos + n < src.size() ? src[pos + n] : '\0'; }
char Tokenizer::advance() {
    if (isAtEnd()) return '\0';
    char c = src[pos++];
    if (c == '\n') { ++line; column = 1; } else ++column;
    return c;
}
bool Tokenizer::isAlpha(char c) const { return std::isalpha(static_cast<unsigned char>(c)) || c == '_'; }
bool Tokenizer::isAlphaNumeric(char c) const { return std::isalnum(static_cast<unsigned char>(c)) || c == '_'; }

void Tokenizer::skipTrivia() {
    for (;;) {
        while (!isAtEnd() && std::isspace(static_cast<unsigned char>(peek()))) advance();
        if (peek() == '/' && peek(1) == '/') {
            while (!isAtEnd() && peek() != '\n') advance();
        } else if (peek() == '/' && peek(1) == '*') {
            const auto startLine = line, startColumn = column;
            advance(); advance();
            while (!isAtEnd() && !(peek() == '*' && peek(1) == '/')) advance();
            if (isAtEnd()) throw std::runtime_error("Unterminated block comment at " + std::to_string(startLine) + ":" + std::to_string(startColumn));
            advance(); advance();
        } else break;
    }
}

std::vector<Token> Tokenizer::Tokenize() {
    std::vector<Token> out;
    auto emit = [&](TokenType t, std::string text, std::size_t ln, std::size_t col) { out.emplace_back(t, std::move(text), ln, col); };
    while (true) {
        skipTrivia();
        if (isAtEnd()) break;
        const auto ln = line, col = column;
        char c = advance();
        if (isAlpha(c)) {
            std::string word(1, c);
            while (isAlphaNumeric(peek())) word += advance();
            emit(GetTokenType(word), word, ln, col); continue;
        }
        if (std::isdigit(static_cast<unsigned char>(c)) || (c == '.' && std::isdigit(static_cast<unsigned char>(peek())))) {
            std::string number(1, c);
            bool dot = c == '.';
            while (std::isdigit(static_cast<unsigned char>(peek()))) number += advance();
            if (!dot && peek() == '.') {
                dot = true; number += advance();
                while (std::isdigit(static_cast<unsigned char>(peek()))) number += advance();
            }
            if (peek() == 'e' || peek() == 'E') {
                number += advance();
                if (peek() == '+' || peek() == '-') number += advance();
                if (!std::isdigit(static_cast<unsigned char>(peek()))) throw std::runtime_error("Malformed exponent at " + std::to_string(ln) + ":" + std::to_string(col));
                while (std::isdigit(static_cast<unsigned char>(peek()))) number += advance();
            }
            emit(TokenType::Number, number, ln, col); continue;
        }
        auto two = [&](char expected, TokenType yes, TokenType no) {
            if (peek() == expected) { std::string s{c, advance()}; emit(yes, s, ln, col); }
            else emit(no, std::string(1, c), ln, col);
        };
        switch (c) {
            case '(': emit(TokenType::LParen, "(", ln, col); break; case ')': emit(TokenType::RParen, ")", ln, col); break;
            case '{': emit(TokenType::LBrace, "{", ln, col); break; case '}': emit(TokenType::RBrace, "}", ln, col); break;
            case ',': emit(TokenType::Comma, ",", ln, col); break; case '.': emit(TokenType::Dot, ".", ln, col); break;
            case ';': emit(TokenType::Semicolon, ";", ln, col); break; case '+': emit(TokenType::Plus, "+", ln, col); break;
            case '-': emit(TokenType::Minus, "-", ln, col); break; case '*': emit(TokenType::Star, "*", ln, col); break;
            case '/': emit(TokenType::Slash, "/", ln, col); break; case '=': two('=', TokenType::EqualEqual, TokenType::Equal); break;
            case '!': two('=', TokenType::BangEqual, TokenType::Bang); break; case '<': two('=', TokenType::LessEqual, TokenType::Less); break;
            case '>': two('=', TokenType::GreaterEqual, TokenType::Greater); break;
            case '&': if (peek() == '&') { advance(); emit(TokenType::AndAnd, "&&", ln, col); } else throw std::runtime_error("Unexpected '&' at " + std::to_string(ln) + ":" + std::to_string(col)); break;
            case '|': if (peek() == '|') { advance(); emit(TokenType::OrOr, "||", ln, col); } else throw std::runtime_error("Unexpected '|' at " + std::to_string(ln) + ":" + std::to_string(col)); break;
            default: throw std::runtime_error("Unexpected character '" + std::string(1, c) + "' at " + std::to_string(ln) + ":" + std::to_string(col));
        }
    }
    out.emplace_back(TokenType::EndOfFile, "", line, column);
    return out;
=======
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include "token.h"
#include "lexer.h"

Tokenizer::Tokenizer(std::string_view source)
    : src(source)
{
}

bool Tokenizer::isAtEnd() const
{
    return pos >= src.length();
}

char Tokenizer::peek() const
{
    if (isAtEnd()) return '\0';
    return src[pos];
}

char Tokenizer::advance()
{
    if (isAtEnd()) return '\0';
    return src[pos++];
}

bool Tokenizer::isAlpha(char c)
{
    return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
}

bool Tokenizer::isAlphaNumeric(char c)
{
    return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
}

std::vector<Token> Tokenizer::Tokenize()
{
    std::vector<Token> tokens;

    while (!isAtEnd())
    {
        char c = peek();

        if (std::isspace(static_cast<unsigned char>(c)))
        {
            advance();
            continue;
        }

        switch (c)
        {
            case '(':
                tokens.emplace_back(TokenType::LParen, "(");
                advance();
                continue;

            case ')':
                tokens.emplace_back(TokenType::RParen, ")");
                advance();
                continue;

            case '{':
                tokens.emplace_back(TokenType::LBrace, "{");
                advance();
                continue;

            case '}':
                tokens.emplace_back(TokenType::RBrace, "}");
                advance();
                continue;

            case ',':
                tokens.emplace_back(TokenType::Comma, ",");
                advance();
                continue;

            case '.':
                tokens.emplace_back(TokenType::Dot, ".");
                advance();
                continue;

            case '=':
                tokens.emplace_back(TokenType::Equal, "=");
                advance();
                continue;

            case '+':
                tokens.emplace_back(TokenType::Plus, "+");
                advance();
                continue;

            case '-':
                tokens.emplace_back(TokenType::Minus, "-");
                advance();
                continue;

            case '*':
                tokens.emplace_back(TokenType::Star, "*");
                advance();
                continue;

            case '/':
                tokens.emplace_back(TokenType::Slash, "/");
                advance();
                continue;
        }

        if (isAlpha(c))
        {
            std::string word;

            while (!isAtEnd() && isAlphaNumeric(peek()))
            {
                word += advance();
            }

            tokens.emplace_back(GetTokenType(word), word);
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(c)))
        {
            std::string number;

            while (!isAtEnd() &&
                   (std::isdigit(static_cast<unsigned char>(peek())) ||
                    peek() == '.'))
            {
                number += advance();
            }

            tokens.emplace_back(TokenType::Number, number);
            continue;
        }

        tokens.emplace_back(
            TokenType::Unknown,
            std::string(1, advance())
        );
    }

    tokens.emplace_back(TokenType::EndOfFile, "");
    return tokens;
>>>>>>> add65a64fca3939c5e276727d42440640e4d747a
}
