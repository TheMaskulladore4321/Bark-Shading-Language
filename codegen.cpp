#include "codegen.h"
#include <stdexcept>

<<<<<<< HEAD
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
=======
std::string GLSLGenerator::GenerateExpr(Expr* expr)
{
    if (auto lit =
        dynamic_cast<LiteralExpr*>(expr))
    {
        return lit->value;
    }

    if (auto var =
        dynamic_cast<VariableExpr*>(expr))
    {
        return var->name;
    }

    if (auto unary =
        dynamic_cast<UnaryExpr*>(expr))
    {
        return unary->op.lexeme +
            GenerateExpr(
                unary->operand
            );
    }

    if (auto bin =
        dynamic_cast<BinaryExpr*>(expr))
    {
        return "("
            + GenerateExpr(bin->left)
            + " "
            + bin->op.lexeme
            + " "
            + GenerateExpr(bin->right)
            + ")";
    }

    if (auto call =
        dynamic_cast<CallExpr*>(expr))
    {
        std::string result =
            call->name + "(";

        for (size_t i = 0;
            i < call->args.size();
            i++)
        {
            result +=
                GenerateExpr(
                    call->args[i]
                );

            if (i + 1 < call->args.size())
                result += ", ";
        }

        result += ")";

        return result;
    }

    if (auto member =
        dynamic_cast<MemberExpr*>(expr))
    {
        return
            GenerateExpr(
                member->object
            )
            + "."
            + member->member;
    }
    throw std::runtime_error(
        "Unknown expression type"
    );
}

std::string GLSLGenerator::GenerateStatement(Statement* stmt)
{
    if (auto decl =
        dynamic_cast<VarDeclStmt*>(stmt))
    {
        return
            decl->type
            + " "
            + decl->name
            + " = "
            + GenerateExpr(
                decl->initializer
            )
            + ";";
    }

    if (auto assign =
        dynamic_cast<AssignmentStmt*>(stmt))
    {
        return
            GenerateExpr(
                assign->target
            )
            + " = "
            + GenerateExpr(
                assign->value
            )
            + ";";
    }
    throw std::runtime_error(
        "Unknown statement type"
    );
}

std::string GLSLGenerator::GenerateGlobals(const Program& program, bool vertex)
{
    std::string result;

    for (const auto& g : program.globals)
    {
        if (g.qualifier == "uniform")
        {
            result +=
                "uniform "
                + g.type
                + " "
                + g.name
                + ";\n";
        }

        else if (g.qualifier == "varying")
        {
            result +=
                (vertex ? "out " : "in ");

            result +=
                g.type
                + " "
                + g.name
                + ";\n";
        }

        else if (g.qualifier == "input")
        {
            if (vertex)
            {
                result +=
                    "in "
                    + g.type
                    + " "
                    + g.name
                    + ";\n";
            }
        }

        else if (g.qualifier == "output")
        {
            if (!vertex)
            {
                result +=
                    "out "
                    + g.type
                    + " "
                    + g.name
                    + ";\n";
            }
        }
    }

    return result;
}

std::string GLSLGenerator::GenerateFragment(
    const Program& program)
{
    std::string glsl;

    glsl += "#version 330\n\n";

    glsl +=
        GenerateGlobals(
            program,
            false
        );

    glsl += "\n";

    glsl +=
        "void main()\n{\n";

    for (auto stmt :
         program.fragment.statements)
    {
        glsl += "    ";

        glsl +=
            GenerateStatement(
                stmt
            );

        glsl += "\n";
    }

    glsl += "}\n";

    return glsl;
}

std::string GLSLGenerator::GenerateVertex(
    const Program& program)
{
    std::string glsl;

    glsl += "#version 330\n\n";

    glsl +=
        GenerateGlobals(
            program,
            true
        );

    glsl += "\n";

    glsl +=
        "void main()\n{\n";

    for (auto stmt :
         program.vertex.statements)
    {
        glsl += "    ";

        glsl +=
            GenerateStatement(
                stmt
            );

        glsl += "\n";
    }

    glsl += "}\n";

    if (program.vertex.statements.empty())
    {
        return R"(#version 330

            in vec3 vertexPosition;
            in vec2 vertexTexCoord;

            out vec2 UV;

            uniform mat4 mvp;

            void main()
            {
                UV = vertexTexCoord;

                gl_Position =
                    mvp *
                    vec4(
                        vertexPosition,
                        1.0
                    );
            }
        }
        )";
    }

    return glsl;
}
>>>>>>> add65a64fca3939c5e276727d42440640e4d747a
