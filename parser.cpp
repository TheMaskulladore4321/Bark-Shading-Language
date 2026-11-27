#include "parser.h"
#include <stdexcept>
<<<<<<< HEAD

Parser::Parser(const std::vector<Token>& toks) : tokens(toks) {}
const Token& Parser::Peek() const { return tokens.at(current); }
const Token& Parser::Previous() const { return tokens.at(current - 1); }
bool Parser::IsAtEnd() const { return Peek().type == TokenType::EndOfFile; }
Token Parser::Advance() { if (!IsAtEnd()) ++current; return Previous(); }
bool Parser::Check(TokenType t) const { return !IsAtEnd() && Peek().type == t; }
bool Parser::Match(TokenType t) { if (!Check(t)) return false; Advance(); return true; }
Token Parser::Consume(TokenType t, const std::string& message) {
    if (Check(t)) return Advance();
    const auto& p = Peek();
    throw std::runtime_error(message + " at " + std::to_string(p.line) + ":" + std::to_string(p.column) + "; found '" + (p.lexeme.empty() ? TokenName(p.type) : p.lexeme) + "'");
}
void Parser::ConsumeTerminator() { Match(TokenType::Semicolon); }

VariableDecl Parser::ParseDeclaration() {
    auto q = Advance().lexeme;
    std::string type = Advance().lexeme;
    auto name = Consume(TokenType::Identifier, "Expected declaration name").lexeme;
    ConsumeTerminator();
    return {q, type, name};
}
ShaderBlock Parser::ParseShaderBlock() {
    Advance(); Consume(TokenType::LBrace, "Expected '{' after shader stage");
    ShaderBlock block;
    while (!Check(TokenType::RBrace) && !IsAtEnd()) block.statements.push_back(ParseStatement());
    Consume(TokenType::RBrace, "Expected '}' to close shader block");
    return block;
}
Program Parser::Parse() {
    Program p;
    while (!IsAtEnd()) {
        if (Check(TokenType::Uniform) || Check(TokenType::Input) || Check(TokenType::Output) || Check(TokenType::Varying)) p.globals.push_back(ParseDeclaration());
        else if (Check(TokenType::Vertex)) { if (p.hasVertex) throw std::runtime_error("Duplicate vertex block"); p.vertex = ParseShaderBlock(); p.hasVertex = true; }
        else if (Check(TokenType::Fragment)) { if (p.hasFragment) throw std::runtime_error("Duplicate fragment block"); p.fragment = ParseShaderBlock(); p.hasFragment = true; }
        else { const auto& t = Peek(); throw std::runtime_error("Unexpected token '" + t.lexeme + "' at " + std::to_string(t.line) + ":" + std::to_string(t.column)); }
    }
    if (!p.hasVertex || !p.hasFragment) throw std::runtime_error("A Bark program must define both vertex and fragment blocks");
    return p;
}

ExprPtr Parser::ParseExpression() { return ParseOr(); }
#define BINARY_LEVEL(FN, NEXT, ...) \
ExprPtr Parser::FN() { ExprPtr e = NEXT(); while ((__VA_ARGS__)) { Token op = Advance(); auto r = NEXT(); e = std::make_unique<BinaryExpr>(std::move(e), std::move(op), std::move(r)); } return e; }
BINARY_LEVEL(ParseOr, ParseAnd, Check(TokenType::OrOr))
BINARY_LEVEL(ParseAnd, ParseEquality, Check(TokenType::AndAnd))
BINARY_LEVEL(ParseEquality, ParseComparison, Check(TokenType::EqualEqual) || Check(TokenType::BangEqual))
BINARY_LEVEL(ParseComparison, ParseAddition, Check(TokenType::Less) || Check(TokenType::LessEqual) || Check(TokenType::Greater) || Check(TokenType::GreaterEqual))
BINARY_LEVEL(ParseAddition, ParseMultiplication, Check(TokenType::Plus) || Check(TokenType::Minus))
BINARY_LEVEL(ParseMultiplication, ParseUnary, Check(TokenType::Star) || Check(TokenType::Slash))
#undef BINARY_LEVEL
ExprPtr Parser::ParseUnary() {
    if (Check(TokenType::Minus) || Check(TokenType::Bang)) { Token op = Advance(); return std::make_unique<UnaryExpr>(std::move(op), ParseUnary()); }
    return ParsePostfix();
}
ExprPtr Parser::ParsePostfix() {
    auto e = ParsePrimary();
    while (Match(TokenType::Dot)) {
        auto member = Consume(TokenType::Identifier, "Expected member name after '.'").lexeme;
        e = std::make_unique<MemberExpr>(std::move(e), std::move(member));
    }
    return e;
}
ExprPtr Parser::ParsePrimary() {
    if (Check(TokenType::Number)) return std::make_unique<LiteralExpr>(Advance().lexeme);
    if (Check(TokenType::Identifier) || Check(TokenType::Vec2) || Check(TokenType::Vec3) || Check(TokenType::Vec4) || Check(TokenType::Float) || Check(TokenType::Int) || Check(TokenType::Bool)) {
        std::string name = Advance().lexeme;
        if (Match(TokenType::LParen)) {
            std::vector<ExprPtr> args;
            if (!Check(TokenType::RParen)) { do { args.push_back(ParseExpression()); } while (Match(TokenType::Comma)); }
            Consume(TokenType::RParen, "Expected ')' after arguments");
            return std::make_unique<CallExpr>(std::move(name), std::move(args));
        }
        return std::make_unique<VariableExpr>(std::move(name));
    }
    if (Match(TokenType::LParen)) { auto e = ParseExpression(); Consume(TokenType::RParen, "Expected ')' after expression"); return e; }
    const auto& t = Peek(); throw std::runtime_error("Expected expression at " + std::to_string(t.line) + ":" + std::to_string(t.column));
}
StatementPtr Parser::ParseStatement() {
    if (Check(TokenType::Float) || Check(TokenType::Int) || Check(TokenType::Bool) || Check(TokenType::Vec2) || Check(TokenType::Vec3) || Check(TokenType::Vec4)) {
        std::string type = Advance().lexeme;
        std::string name = Consume(TokenType::Identifier, "Expected variable name").lexeme;
        Consume(TokenType::Equal, "Expected '=' in variable declaration");
        auto init = ParseExpression(); ConsumeTerminator();
        return std::make_unique<VarDeclStmt>(std::move(type), std::move(name), std::move(init));
    }
    auto target = ParseExpression();
    Consume(TokenType::Equal, "Expected '=' in assignment");
    auto value = ParseExpression(); ConsumeTerminator();
    if (dynamic_cast<VariableExpr*>(target.get()) == nullptr && dynamic_cast<MemberExpr*>(target.get()) == nullptr)
        throw std::runtime_error("Assignment target must be a variable or member access");
    return std::make_unique<AssignmentStmt>(std::move(target), std::move(value));
=======
#include <iostream>

Token& Parser::Peek()
{
    return tokens[current];
}

Token& Parser::Previous()
{
    return tokens[current - 1];
}

bool Parser::IsAtEnd()
{
    return Peek().type == TokenType::EndOfFile;
}

Token Parser::Advance()
{
    if (!IsAtEnd())
        current++;

    return Previous();
}

bool Parser::Check(TokenType type)
{
    if (IsAtEnd())
        return false;

    return Peek().type == type;
}

bool Parser::Match(TokenType type)
{
    if (!Check(type))
        return false;

    Advance();
    return true;
}

Token Parser::Consume(TokenType expected, const std::string& message)
{
    if (Check(expected))
        return Advance();

    throw std::runtime_error(message);
}

Parser::Parser(const std::vector<Token>& toks)
    : tokens(toks)
{
}

VariableDecl Parser::ParseDeclaration()
{
    VariableDecl decl;

    decl.qualifier =
        Advance().lexeme;

    decl.type =
        Advance().lexeme;

    decl.name =
        Consume(
            TokenType::Identifier,
            "Expected variable name"
        ).lexeme;

    return decl;
}

ShaderBlock Parser::ParseShaderBlock()
{
    ShaderBlock block;

    Advance();

    Consume(
        TokenType::LBrace,
        "Expected {"
    );

    while (
        !Check(TokenType::RBrace) &&
        !IsAtEnd()
    )
    {
        block.statements.push_back(
            ParseStatement()
        );
    }

    Consume(
        TokenType::RBrace,
        "Expected }"
    );

    return block;
}

Program Parser::Parse()
{
    Program program;

    while (!IsAtEnd())
    {
        if (Check(TokenType::Uniform) ||
            Check(TokenType::Input) ||
            Check(TokenType::Output) ||
            Check(TokenType::Varying))
        {
            program.globals.push_back(
                ParseDeclaration()
            );
        }
        else if (Check(TokenType::Vertex))
        {
            program.vertex =
                ParseShaderBlock();
        }
        else if (Check(TokenType::Fragment))
        {
            program.fragment =
                ParseShaderBlock();
        }
        else
        {
            throw std::runtime_error(
                "Unexpected token"
            );
        }
    }

    return program;
}

Expr* Parser::ParseExpression()
{
    return ParseAddition();
}

Expr* Parser::ParseAddition()
{
    Expr* expr =
        ParseMultiplication();

    while (
        Check(TokenType::Plus) ||
        Check(TokenType::Minus)
    )
    {
        Token op = Advance();

        Expr* right =
            ParseMultiplication();

        expr =
            new BinaryExpr(
                expr,
                op,
                right
            );
    }

    return expr;
}

Expr* Parser::ParseMultiplication()
{
    Expr* expr =
        ParseUnary();

    while (
        Check(TokenType::Star) ||
        Check(TokenType::Slash)
    )
    {
        Token op = Advance();

        Expr* right =
            ParseUnary();

        expr =
            new BinaryExpr(
                expr,
                op,
                right
            );
    }

    return expr;
}

Expr* Parser::ParsePrimary()
{
    if (Check(TokenType::Number))
    {
        return new LiteralExpr(
            Advance().lexeme
        );
    }

    if (
        Check(TokenType::Identifier) ||
        Check(TokenType::Vec2) ||
        Check(TokenType::Vec3) ||
        Check(TokenType::Vec4)
    )
    {
        std::string name =
            Advance().lexeme;

        if (Check(TokenType::LParen))
        {
            Advance();

            std::vector<Expr*> args;

            if (!Check(TokenType::RParen))
            {
                do
                {
                    args.push_back(
                        ParseExpression()
                    );

                    if (!Check(TokenType::Comma))
                        break;

                    Advance();

                } while (true);
            }

            Consume(
                TokenType::RParen,
                "Expected )"
            );

            return new CallExpr(
                name,
                args
            );
        }

        if (Check(TokenType::Dot))
        {
            Advance();

            std::string member =
                Consume(
                    TokenType::Identifier,
                    "Expected member"
                ).lexeme;

            return new MemberExpr(
                new VariableExpr(name),
                member
            );
        }

        return new VariableExpr(name);
    }

    if (Check(TokenType::LParen))
    {
        Advance();

        Expr* expr =
            ParseExpression();

        Consume(
            TokenType::RParen,
            "Expected )"
        );

        return expr;
    }

    throw std::runtime_error(
        "Expected expression"
    );
}

Expr* Parser::ParseUnary()
{
    if (Check(TokenType::Minus))
    {
        Token op =
            Advance();

        Expr* right =
            ParseUnary();

        return new UnaryExpr(
            op,
            right
        );
    }

    return ParsePrimary();
}

Statement* Parser::ParseStatement()
{
    if (
        Check(TokenType::Float) ||
        Check(TokenType::Int) ||
        Check(TokenType::Bool) ||
        Check(TokenType::Vec2) ||
        Check(TokenType::Vec3) ||
        Check(TokenType::Vec4)
    )
    {
        std::string type =
            Advance().lexeme;

        std::string name =
            Consume(
                TokenType::Identifier,
                "Expected variable name"
            ).lexeme;

        Consume(
            TokenType::Equal,
            "Expected ="
        );

        Expr* init =
            ParseExpression();

        return new VarDeclStmt(
            type,
            name,
            init
        );
    }

    Expr* left =
        ParseExpression();

    Consume(
        TokenType::Equal,
        "Expected ="
    );

    Expr* right =
        ParseExpression();

    return new AssignmentStmt(
        left,
        right
    );
>>>>>>> add65a64fca3939c5e276727d42440640e4d747a
}
