#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
#include "lexer/lexer.hpp"
#include "parser/parser.hpp"
#include "sema/type_checker.hpp"
#include "codegen/js_backend.hpp"

void printSuccess(const std::string& file, const std::string& outFile, long long ms) {
    std::cout << "  \033[33m(o_\033[0m   \033[36m❄️ Glacier v0.1.0\033[0m  |  Target: JavaScript\n"
              << "  //\\   ⚡ Building " << file << "...\n"
              << "  \033[33mV_/_\033[0m  \033[32m✓ Done in " << ms << "ms\033[0m (" << outFile << ")\n";
}

void printError(const std::string& file, const std::string& msg) {
    std::cout << "  \033[31m(x_\033[0m   \033[36m❄️ Glacier v0.1.0\033[0m\n"
              << "  //\\   \033[31m✖ Error in " << file << "\033[0m\n"
              << "  \033[33mV_/_\033[0m    " << msg << "\n";
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    if (argc < 3 || std::string(argv[1]) != "build") {
        std::cout << "Usage: glacier build <file.pgs>\n";
        return 1;
    }
    std::string inputFile = argv[2], outputFile = "out.js";
    auto start = std::chrono::high_resolution_clock::now();

    std::ifstream file(inputFile);
    if (!file.is_open()) { printError(inputFile, "Cannot open file"); return 1; }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string sourceCode = buffer.str(); // Сохраняем строку в памяти на все время компиляции!

    try {
        auto tokens = Lexer(sourceCode).tokenize();
        auto ast = Parser(tokens).parseProgram();
        TypeChecker().check(ast);
        std::ofstream(outputFile) << JsBackend::generate(ast);
    } catch (const std::exception& e) {
        printError(inputFile, e.what());
        return 1;
    }

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::high_resolution_clock::now() - start).count();
    printSuccess(inputFile, outputFile, ms);
    return 0;
}
