#include "token.h"

std::string TokenName(TokenType t) {
    switch (t) {
        case TokenType::Uniform: return "uniform"; case TokenType::Input: return "input";
        case TokenType::Output: return "output"; case TokenType::Varying: return "varying";
        case TokenType::Vertex: return "vertex"; case TokenType::Fragment: return "fragment";
        case TokenType::Float: return "float"; case TokenType::Int: return "int";
        case TokenType::Bool: return "bool"; case TokenType::Vec2: return "vec2";
        case TokenType::Vec3: return "vec3"; case TokenType::Vec4: return "vec4";
        case TokenType::Identifier: return "identifier"; case TokenType::Number: return "number";
        case TokenType::LParen: return "("; case TokenType::RParen: return ")";
        case TokenType::LBrace: return "{"; case TokenType::RBrace: return "}";
        case TokenType::Comma: return ","; case TokenType::Dot: return ".";
        case TokenType::Semicolon: return ";"; case TokenType::Equal: return "=";
        case TokenType::EqualEqual: return "=="; case TokenType::Bang: return "!";
        case TokenType::BangEqual: return "!="; case TokenType::Less: return "<";
        case TokenType::LessEqual: return "<="; case TokenType::Greater: return ">";
        case TokenType::GreaterEqual: return ">="; case TokenType::AndAnd: return "&&";
        case TokenType::OrOr: return "||"; case TokenType::Plus: return "+";
        case TokenType::Minus: return "-"; case TokenType::Star: return "*";
        case TokenType::Slash: return "/"; case TokenType::EndOfFile: return "end of file";
        default: return "unknown token";
    }
}

TokenType GetTokenType(const std::string& s) {
    if (s == "uniform") return TokenType::Uniform;
    if (s == "input") return TokenType::Input;
    if (s == "output") return TokenType::Output;
    if (s == "varying") return TokenType::Varying;
    if (s == "vertex") return TokenType::Vertex;
    if (s == "fragment") return TokenType::Fragment;
    if (s == "float") return TokenType::Float;
    if (s == "int") return TokenType::Int;
    if (s == "bool") return TokenType::Bool;
    if (s == "vec2") return TokenType::Vec2;
    if (s == "vec3") return TokenType::Vec3;
    if (s == "vec4") return TokenType::Vec4;
    return TokenType::Identifier;
}
