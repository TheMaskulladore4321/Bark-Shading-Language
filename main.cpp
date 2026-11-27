#include "lexer.h"
#include "parser.h"
#include "codegen.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;
static std::string readFile(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Could not open input file: " + path.string());
    std::ostringstream buffer; buffer << in.rdbuf(); return buffer.str();
}
static void writeFile(const fs::path& path, const std::string& contents) {
    std::ofstream out(path, std::ios::binary);
    if (!out) throw std::runtime_error("Could not write output file: " + path.string());
    out << contents;
    if (!out) throw std::runtime_error("Failed while writing: " + path.string());
}
static void usage(const char* exe) {
    std::cout << "Bark compiler\nUsage: " << exe << " <input.bark> [-o output-directory] [--tokens]\n"
              << "Generates vertex.glsl and fragment.glsl (GLSL 330).\n";
}
int main(int argc, char** argv) {
    if (argc < 2) { usage(argv[0]); return 2; }
    fs::path input = argv[1], output = "build";
    bool showTokens = false;
    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-o" && i + 1 < argc) output = argv[++i];
        else if (arg == "--tokens") showTokens = true;
        else if (arg == "--help" || arg == "-h") { usage(argv[0]); return 0; }
        else { std::cerr << "Unknown argument: " << arg << "\n"; usage(argv[0]); return 2; }
    }
    try {
        const auto source = readFile(input);
        Tokenizer lexer(source);
        auto tokens = lexer.Tokenize();
        if (showTokens) for (const auto& t : tokens)
            std::cout << t.line << ':' << t.column << "  " << TokenName(t.type) << "  " << t.lexeme << '\n';
        Parser parser(tokens);
        auto program = parser.Parse();
        GLSLGenerator generator;
        const auto vertex = generator.GenerateVertex(program);
        const auto fragment = generator.GenerateFragment(program);
        fs::create_directories(output);
        writeFile(output / "vertex.glsl", vertex);
        writeFile(output / "fragment.glsl", fragment);
        std::cout << "Compiled " << input.string() << " successfully.\n"
                  << "  " << (output / "vertex.glsl").string() << "\n"
                  << "  " << (output / "fragment.glsl").string() << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Bark error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
