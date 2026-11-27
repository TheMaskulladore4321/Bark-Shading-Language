#pragma once
#include <vector>
#include "token.h"
#include "ast.h"

class Parser {
    std::vector<Token> tokens;
    std::size_t current = 0;
    const Token& Peek() const; const Token& Previous() const; bool IsAtEnd() const;
    Token Advance(); bool Check(TokenType type) const; bool Match(TokenType type);
    Token Consume(TokenType expected, const std::string& message);
    void ConsumeTerminator();
    VariableDecl ParseDeclaration(); ShaderBlock ParseShaderBlock(); StatementPtr ParseStatement();
    ExprPtr ParseExpression(); ExprPtr ParseOr(); ExprPtr ParseAnd(); ExprPtr ParseEquality(); ExprPtr ParseComparison();
    ExprPtr ParseAddition(); ExprPtr ParseMultiplication(); ExprPtr ParseUnary(); ExprPtr ParsePostfix(); ExprPtr ParsePrimary();
public:
    explicit Parser(const std::vector<Token>& toks);
    Program Parse();
};
