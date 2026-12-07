#pragma once
#include "../lexer/token.hpp"
#include <vector>
#include <string>
#include <variant>
#include <stdexcept>

enum class ExprKind { Number, String, Html, Rich, Identifier };
struct Expr { ExprKind kind; std::string value; };
struct VarDecl { std::string modifier, name, typeName; Expr init; };
struct PrintStmt { Expr arg; };
using Stmt = std::variant<VarDecl, PrintStmt>;

class Parser {
    const std::vector<Token>& tokens;
    size_t pos = 0;

    const Token& peek() const { return tokens[pos]; }
    const Token& advance() { return tokens[pos++]; }
    const Token& expect(TokenType type, const std::string& errMsg) {
        if (peek().type != type) throw std::runtime_error(errMsg + " at line " + std::to_string(peek().line));
        return advance();
    }

    Expr parseExpr() {
        const Token& tok = advance();
        switch (tok.type) {
            case TokenType::Number:     return {ExprKind::Number, std::string(tok.lexeme)};
            case TokenType::String:     return {ExprKind::String, std::string(tok.lexeme)};
            case TokenType::LitHtml:    return {ExprKind::Html, std::string(tok.lexeme)};
            case TokenType::LitRich:    return {ExprKind::Rich, std::string(tok.lexeme)};
            case TokenType::Identifier: return {ExprKind::Identifier, std::string(tok.lexeme)};
            default: throw std::runtime_error("Expected expression at line " + std::to_string(tok.line));
        }
    }

public:
    explicit Parser(const std::vector<Token>& toks) : tokens(toks) {}

    std::vector<Stmt> parseProgram() {
        std::vector<Stmt> program;
        while (peek().type != TokenType::EndOfFile) {
            const Token& tok = peek();
            if (tok.type == TokenType::KwConst || tok.type == TokenType::KwLet || tok.type == TokenType::KwSignal) {
                std::string mod(advance().lexeme);
                Token nameTok = expect(TokenType::Identifier, "Expected variable name");
                std::string name(nameTok.lexeme);

                std::string typeName = "auto";
                if (peek().type == TokenType::Colon) {
                    advance(); // пропускаем ':'
                    Token typeTok = advance();
                    typeName = std::string(typeTok.lexeme);
                }

                expect(TokenType::Equal, "Expected '='");
                Expr initExpr = parseExpr();
                if (peek().type == TokenType::Semicolon) advance();
                program.push_back(VarDecl{mod, name, typeName, initExpr});
            } else if (tok.type == TokenType::KwPrint) {
                advance();
                expect(TokenType::LParen, "Expected '('");
                Expr arg = parseExpr();
                expect(TokenType::RParen, "Expected ')'");
                if (peek().type == TokenType::Semicolon) advance();
                program.push_back(PrintStmt{arg});
            } else {
                throw std::runtime_error("Unexpected token at line " + std::to_string(tok.line));
            }
        }
        return program;
    }
};
