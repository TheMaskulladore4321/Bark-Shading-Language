#pragma once
<<<<<<< HEAD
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
=======

#include <vector>

#include "token.h"
#include "ast.h"

class Parser
{
private:
    std::vector<Token> tokens;
    size_t current = 0;

    Token& Peek();
    Token& Previous();
    bool IsAtEnd();
    Token Advance();
    bool Check(TokenType type);
    bool Match(TokenType type);
    Token Consume(TokenType expected, const std::string& message);

    Expr* ParseExpression();

    Expr* ParsePrimary();

    Statement* ParseStatement();

    Expr* ParseAddition();

    Expr* ParseMultiplication();

    Expr* ParseUnary();

public:
    Parser(const std::vector<Token>& toks);

    VariableDecl ParseDeclaration();
    ShaderBlock ParseShaderBlock();
    Program Parse();
};

>>>>>>> add65a64fca3939c5e276727d42440640e4d747a
