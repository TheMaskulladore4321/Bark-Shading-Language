#pragma once
<<<<<<< HEAD
#include <string>
#include "ast.h"
class GLSLGenerator {
    std::string GenerateExpr(const Expr* expr) const;
    std::string GenerateStatement(const Statement* stmt) const;
    std::string GenerateGlobals(const Program& program, bool vertex) const;
public:
    std::string GenerateVertex(const Program& program) const;
    std::string GenerateFragment(const Program& program) const;
};
=======

#include <string>

#include "ast.h"

class GLSLGenerator
{
public:
    std::string GenerateVertex(
        const Program& program);

    std::string GenerateFragment(
        const Program& program);

private:
    std::string GenerateExpr(
        Expr* expr);

    std::string GenerateStatement(
        Statement* stmt);

    std::string GenerateGlobals(
        const Program& program,
        bool vertex);
};
>>>>>>> add65a64fca3939c5e276727d42440640e4d747a
