#pragma once
#include "../parser/parser.hpp"
#include "../sema/rich_compiler.hpp"
#include <sstream>
#include <string>

class JsBackend {
    static std::string compileExpr(const Expr& expr) {
        switch (expr.kind) {
            case ExprKind::Number:     return expr.value;
            case ExprKind::Identifier: return expr.value;
            case ExprKind::String:     return "\"" + expr.value + "\"";
            case ExprKind::Html:       return "((h) => { const t = document.createElement('template'); t.innerHTML = `" + expr.value + "`; return t.content; })()";
            case ExprKind::Rich:       return "\"" + RichCompiler::toAnsi(expr.value) + "\"";
        }
        return "null";
    }

public:
    static std::string generate(const std::vector<Stmt>& program) {
        std::ostringstream out;
        out << "// Compiled by Glacier v0.1.0\n";
        out << "const __pgs_signal = (v) => ({ get value() { return v; }, set value(nv) { v = nv; } });\n\n";
        for (const auto& stmt : program) {
            if (std::holds_alternative<VarDecl>(stmt)) {
                const auto& d = std::get<VarDecl>(stmt);
                if (d.modifier == "signal") out << "const " << d.name << " = __pgs_signal(" << compileExpr(d.init) << ");\n";
                else out << d.modifier << " " << d.name << " = " << compileExpr(d.init) << ";\n";
            } else if (std::holds_alternative<PrintStmt>(stmt)) {
                out << "console.log(" << compileExpr(std::get<PrintStmt>(stmt).arg) << ");\n";
            }
        }
        return out.str();
    }
};
