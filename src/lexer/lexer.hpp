#pragma once
#include "token.hpp"
#include <vector>
#include <string_view>
#include <cctype>
#include <stdexcept>
#include <string>

class Lexer {
    std::string_view src;
    size_t pos = 0;
    int line = 1, col = 1;

    char peek(size_t offset = 0) const { return (pos + offset < src.size()) ? src[pos + offset] : '\0'; }
    char advance() {
        char c = peek(); pos++;
        if (c == '\n') { line++; col = 1; } else { col++; }
        return c;
    }

    void skipWhitespaceAndComments() {
        while (pos < src.size()) {
            char c = peek();
            if (std::isspace(static_cast<unsigned char>(c))) advance();
            else if (c == '/' && peek(1) == '/') { while (peek() != '\n' && peek() != '\0') advance(); }
            else break;
        }
    }

    Token readTemplateLiteral(TokenType type, int startLine, int startCol) {
        advance();
        size_t contentStart = pos;
        while (peek() != '`' && peek() != '\0') advance();
        if (peek() == '\0') throw std::runtime_error("Unterminated literal at line " + std::to_string(startLine));
        std::string_view content = src.substr(contentStart, pos - contentStart);
        advance();
        return {type, content, startLine, startCol};
    }

public:
    explicit Lexer(std::string_view source) : src(source) {}

    std::vector<Token> tokenize() {
        std::vector<Token> tokens;
        while (pos < src.size()) {
            skipWhitespaceAndComments();
            if (pos >= src.size()) break;
            int startLine = line, startCol = col;
            char c = peek();

            if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
                size_t start = pos;
                while (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_') advance();
                std::string_view word = src.substr(start, pos - start);

                if (word == "html" && peek() == '`') { tokens.push_back(readTemplateLiteral(TokenType::LitHtml, startLine, startCol)); continue; }
                if (word == "rich" && peek() == '`') { tokens.push_back(readTemplateLiteral(TokenType::LitRich, startLine, startCol)); continue; }

                TokenType type = TokenType::Identifier;
                if (word == "const") type = TokenType::KwConst;
                else if (word == "let") type = TokenType::KwLet;
                else if (word == "signal") type = TokenType::KwSignal;
                else if (word == "print") type = TokenType::KwPrint;
                else if (word == "i32") type = TokenType::TypeI32;
                else if (word == "f32") type = TokenType::TypeF32;
                else if (word == "bool") type = TokenType::TypeBool;
                else if (word == "string") type = TokenType::TypeString;

                tokens.push_back({type, word, startLine, startCol});
                continue;
            }

            if (std::isdigit(static_cast<unsigned char>(c))) {
                size_t start = pos;
                while (std::isdigit(static_cast<unsigned char>(peek()))) advance();
                if (peek() == '.' && std::isdigit(static_cast<unsigned char>(peek(1)))) {
                    advance();
                    while (std::isdigit(static_cast<unsigned char>(peek()))) advance();
                }
                tokens.push_back({TokenType::Number, src.substr(start, pos - start), startLine, startCol});
                continue;
            }

            if (c == '"') {
                advance();
                size_t start = pos;
                while (peek() != '"' && peek() != '\0') advance();
                std::string_view strVal = src.substr(start, pos - start);
                if (peek() == '"') advance();
                tokens.push_back({TokenType::String, strVal, startLine, startCol});
                continue;
            }

            advance();
            switch (c) {
                case ':': tokens.push_back({TokenType::Colon, ":", startLine, startCol}); break;
                case ';': tokens.push_back({TokenType::Semicolon, ";", startLine, startCol}); break;
                case '=': tokens.push_back({TokenType::Equal, "=", startLine, startCol}); break;
                case '(': tokens.push_back({TokenType::LParen, "(", startLine, startCol}); break;
                case ')': tokens.push_back({TokenType::RParen, ")", startLine, startCol}); break;
                default:  tokens.push_back({TokenType::Unknown, src.substr(pos - 1, 1), startLine, startCol}); break;
            }
        }
        tokens.push_back({TokenType::EndOfFile, "", line, col});
        return tokens;
    }
};
