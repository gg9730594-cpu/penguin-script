#pragma once
#include <string>
#include <string_view>

class RichCompiler {
    static void replaceAll(std::string& str, std::string_view from, std::string_view to) {
        size_t pos = 0;
        while ((pos = str.find(from, pos)) != std::string::npos) {
            str.replace(pos, from.length(), to);
            pos += to.length();
        }
    }
public:
    static std::string toAnsi(std::string_view raw) {
        std::string res(raw);
        replaceAll(res, "[b]", "\\x1b[1m");
        replaceAll(res, "[/b]", "\\x1b[22m");
        replaceAll(res, "[color=red]", "\\x1b[31m");
        replaceAll(res, "[color=green]", "\\x1b[32m");
        replaceAll(res, "[color=cyan]", "\\x1b[36m");
        replaceAll(res, "[/color]", "\\x1b[0m");
        return res;
    }
};
