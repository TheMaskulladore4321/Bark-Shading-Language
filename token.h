#pragma once
<<<<<<< HEAD
#include <cstddef>
#include <string>
#include <utility>

enum class TokenType {
    Uniform, Input, Output, Varying, Vertex, Fragment,
    Float, Int, Bool, Vec2, Vec3, Vec4,
    Identifier, Number,
    LParen, RParen, LBrace, RBrace, Comma, Dot, Semicolon,
    Equal, EqualEqual, Bang, BangEqual, Less, LessEqual, Greater, GreaterEqual,
    AndAnd, OrOr, Plus, Minus, Star, Slash,
    EndOfFile, Unknown
};

struct Token {
    TokenType type;
    std::string lexeme;
    std::size_t line;
    std::size_t column;
    Token(TokenType t, std::string l, std::size_t ln = 1, std::size_t col = 1)
        : type(t), lexeme(std::move(l)), line(ln), column(col) {}
};

TokenType GetTokenType(const std::string& token);
std::string TokenName(TokenType type);
=======
#include <string>


enum class TokenType
{
    Uniform,
    Input,
    Output,
    Varying,

    Vertex,
    Fragment,

    Float,
    Int,
    Bool,

    Vec2,
    Vec3,
    Vec4,

    Identifier,
    Number,

    LParen,
    RParen,

    LBrace,
    RBrace,

    Comma,
    Dot,

    Equal,

    Plus,
    Minus,
    Star,
    Slash,

    EndOfFile,

    Unknown
};

class Token
{
public:
    TokenType type;
    std::string lexeme;

    Token(TokenType t, const std::string& l)
        : type(t), lexeme(l)
    {}
};

TokenType GetTokenType(const std::string& token);
std::string TokenName(TokenType type);
>>>>>>> add65a64fca3939c5e276727d42440640e4d747a
