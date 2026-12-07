#pragma once
#include "../parser/parser.hpp"
#include <unordered_map>
#include <string>
#include <stdexcept>

class TypeChecker {
    std::unordered_map<std::string, std::string> symbolTable;

    static std::string inferExprType(const Expr& expr, const std::unordered_map<std::string, std::string>& symbols) {
        switch (expr.kind) {
            case ExprKind::Number:     return (expr.value.find('.') != std::string::npos) ? "f32" : "i32";
            case ExprKind::String:     return "string";
            case ExprKind::Html:       return "html";
            case ExprKind::Rich:       return "rich";
            case ExprKind::Identifier: {
                auto it = symbols.find(expr.value);
                if (it == symbols.end()) throw std::runtime_error("Undefined variable '" + expr.value + "'");
                return it->second;
            }
        }
        return "unknown";
    }

public:
    void check(const std::vector<Stmt>& program) {
        symbolTable.clear();
        for (const auto& stmt : program) {
            if (std::holds_alternative<VarDecl>(stmt)) {
                const auto& decl = std::get<VarDecl>(stmt);
                if (symbolTable.count(decl.name)) throw std::runtime_error("Variable '" + decl.name + "' is already declared");
                std::string actualType = inferExprType(decl.init, symbolTable);
                if (decl.typeName != "auto") {
                    bool compatible = (decl.typeName == actualType) || (decl.typeName == "f32" && actualType == "i32");
                    if (!compatible) {
                        throw std::runtime_error("Type mismatch for '" + decl.name + "': expected '" + decl.typeName + "', but got '" + actualType + "'");
                    }
                    symbolTable[decl.name] = decl.typeName;
                } else {
                    symbolTable[decl.name] = actualType;
                }
            } else if (std::holds_alternative<PrintStmt>(stmt)) {
                inferExprType(std::get<PrintStmt>(stmt).arg, symbolTable);
            }
        }
    }
};
