#include "codegen.h"
#include <stdexcept>

std::string GLSLGenerator::GenerateExpr(const Expr* e) const {
    if (auto x = dynamic_cast<const LiteralExpr*>(e)) return x->value;
    if (auto x = dynamic_cast<const VariableExpr*>(e)) return x->name;
    if (auto x = dynamic_cast<const UnaryExpr*>(e)) return x->op.lexeme + "(" + GenerateExpr(x->operand.get()) + ")";
    if (auto x = dynamic_cast<const BinaryExpr*>(e)) return "(" + GenerateExpr(x->left.get()) + " " + x->op.lexeme + " " + GenerateExpr(x->right.get()) + ")";
    if (auto x = dynamic_cast<const CallExpr*>(e)) {
        std::string s = x->name + "(";
        for (std::size_t i = 0; i < x->args.size(); ++i) { if (i) s += ", "; s += GenerateExpr(x->args[i].get()); }
        return s + ")";
    }
    if (auto x = dynamic_cast<const MemberExpr*>(e)) return GenerateExpr(x->object.get()) + "." + x->member;
    throw std::runtime_error("GLSL generator: unknown expression node");
}
std::string GLSLGenerator::GenerateStatement(const Statement* s) const {
    if (auto x = dynamic_cast<const VarDeclStmt*>(s)) return x->type + " " + x->name + " = " + GenerateExpr(x->initializer.get()) + ";";
    if (auto x = dynamic_cast<const AssignmentStmt*>(s)) return GenerateExpr(x->target.get()) + " = " + GenerateExpr(x->value.get()) + ";";
    throw std::runtime_error("GLSL generator: unknown statement node");
}
std::string GLSLGenerator::GenerateGlobals(const Program& p, bool vertex) const {
    std::string s;
    for (const auto& g : p.globals) {
        if (g.qualifier == "uniform") s += "uniform " + g.type + " " + g.name + ";\n";
        else if (g.qualifier == "varying") s += std::string(vertex ? "out " : "in ") + g.type + " " + g.name + ";\n";
        else if (g.qualifier == "input" && vertex) s += "in " + g.type + " " + g.name + ";\n";
        else if (g.qualifier == "output" && !vertex) s += "out " + g.type + " " + g.name + ";\n";
    }
    return s;
}
std::string GLSLGenerator::GenerateVertex(const Program& p) const {
    std::string s = "#version 330\n\n" + GenerateGlobals(p, true) + "\nvoid main() {\n";
    for (const auto& stmt : p.vertex.statements) s += "    " + GenerateStatement(stmt.get()) + "\n";
    return s + "}\n";
}
std::string GLSLGenerator::GenerateFragment(const Program& p) const {
    std::string s = "#version 330\n\n" + GenerateGlobals(p, false) + "\nvoid main() {\n";
    for (const auto& stmt : p.fragment.statements) s += "    " + GenerateStatement(stmt.get()) + "\n";
    return s + "}\n";
}
