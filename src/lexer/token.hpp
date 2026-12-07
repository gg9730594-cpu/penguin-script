#pragma once
#include <string_view>

enum class TokenType {
    KwConst, KwLet, KwSignal, KwPrint,
    TypeI32, TypeF32, TypeBool, TypeString,
    Identifier, Number, String, LitHtml, LitRich,
    Colon, Semicolon, Equal, LParen, RParen,
    EndOfFile, Unknown
};

struct Token { TokenType type; std::string_view lexeme; int line; int column; };
