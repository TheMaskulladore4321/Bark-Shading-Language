#pragma once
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
