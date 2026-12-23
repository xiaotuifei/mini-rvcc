// 驱动入口
#include "rvcc.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {

    if(argc != 2) {
        std::cerr << "Usage: " << argv[0] << " '<expr>'\n";
        return 1;
    }

    try {
        auto tokens = rvcc::tokenize(argv[1]);
        rvcc::AstArena arena;
        rvcc::Node * root = rvcc::parse(tokens, arena);
        rvcc::codegen(root, std::cout);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
}