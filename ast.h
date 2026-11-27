#pragma once
<<<<<<< HEAD
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "token.h"

struct VariableDecl { std::string qualifier, type, name; };
struct Expr { virtual ~Expr() = default; };
using ExprPtr = std::unique_ptr<Expr>;
struct LiteralExpr : Expr { std::string value; explicit LiteralExpr(std::string v) : value(std::move(v)) {} };
struct VariableExpr : Expr { std::string name; explicit VariableExpr(std::string n) : name(std::move(n)) {} };
struct UnaryExpr : Expr { Token op; ExprPtr operand; UnaryExpr(Token o, ExprPtr e) : op(std::move(o)), operand(std::move(e)) {} };
struct BinaryExpr : Expr { ExprPtr left; Token op; ExprPtr right; BinaryExpr(ExprPtr l, Token o, ExprPtr r) : left(std::move(l)), op(std::move(o)), right(std::move(r)) {} };
struct CallExpr : Expr { std::string name; std::vector<ExprPtr> args; CallExpr(std::string n, std::vector<ExprPtr> a) : name(std::move(n)), args(std::move(a)) {} };
struct MemberExpr : Expr { ExprPtr object; std::string member; MemberExpr(ExprPtr o, std::string m) : object(std::move(o)), member(std::move(m)) {} };
struct Statement { virtual ~Statement() = default; };
using StatementPtr = std::unique_ptr<Statement>;
struct VarDeclStmt : Statement { std::string type, name; ExprPtr initializer; VarDeclStmt(std::string t, std::string n, ExprPtr i) : type(std::move(t)), name(std::move(n)), initializer(std::move(i)) {} };
struct AssignmentStmt : Statement { ExprPtr target, value; AssignmentStmt(ExprPtr t, ExprPtr v) : target(std::move(t)), value(std::move(v)) {} };
struct ShaderBlock { std::vector<StatementPtr> statements; };
struct Program { std::vector<VariableDecl> globals; ShaderBlock vertex, fragment; bool hasVertex = false, hasFragment = false; };
=======

#include <string>
#include <vector>
#include "token.h"

struct VariableDecl
{
    std::string qualifier;
    std::string type;
    std::string name;
};

struct Expr
{
    virtual ~Expr() = default;
};

struct LiteralExpr : Expr
{
    std::string value;

    LiteralExpr(const std::string& v)
        : value(v)
    {
    }
};

struct VariableExpr : Expr
{
    std::string name;

    VariableExpr(const std::string& n)
        : name(n)
    {
    }
};

struct UnaryExpr : Expr
{
    Token op;
    Expr* operand;

    UnaryExpr(
        Token o,
        Expr* e)
        :
        op(o),
        operand(e)
    {
    }
};

struct BinaryExpr : Expr
{
    Expr* left;
    Token op;
    Expr* right;

    BinaryExpr(
        Expr* l,
        Token o,
        Expr* r)
        :
        left(l),
        op(o),
        right(r)
    {
    }
};

struct CallExpr : Expr
{
    std::string name;

    std::vector<Expr*> args;

    CallExpr(
        const std::string& n,
        const std::vector<Expr*>& a)
        :
        name(n),
        args(a)
    {
    }
};

struct MemberExpr : Expr
{
    Expr* object;

    std::string member;

    MemberExpr(
        Expr* obj,
        const std::string& mem)
        :
        object(obj),
        member(mem)
    {
    }
};

struct Statement
{
    virtual ~Statement() = default;
};

struct VarDeclStmt : Statement
{
    std::string type;
    std::string name;

    Expr* initializer;

    VarDeclStmt(
        const std::string& t,
        const std::string& n,
        Expr* init)
        :
        type(t),
        name(n),
        initializer(init)
    {
    }
};

struct AssignmentStmt : Statement
{
    Expr* target;
    Expr* value;

    AssignmentStmt(
        Expr* t,
        Expr* v)
        :
        target(t),
        value(v)
    {
    }
};

struct ShaderBlock
{
    std::vector<Statement*> statements;
};

struct Program
{
    std::vector<VariableDecl> globals;

    ShaderBlock vertex;
    ShaderBlock fragment;
};
>>>>>>> add65a64fca3939c5e276727d42440640e4d747a
