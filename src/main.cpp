#include "lexer.hpp"
#include "parser.hpp"
#include "compiler.hpp"
#include "vm.hpp"
#include <print>
#include <iostream>

int main() {
    std::string_view source = "1 + 2 * 3 - 4 / 2";
    std::print("Ruby source: {}\n", source);

    ruby::Lexer lexer(source);
    auto tokens = lexer.tokenize();

    ruby::Parser parser(std::move(tokens));
    auto expression_res = parser.parse();

    if (!expression_res) {
        std::cerr << "Parse error: " << expression_res.error() << std::endl;
        return 1;
    }

    ruby::Chunk chunk;
    ruby::Compiler compiler(chunk);
    compiler.compile(**expression_res);

    std::print("Executing on VM...\nResult: ");
    ruby::VM vm;
    vm.interpret(chunk);

    return 0;
}
