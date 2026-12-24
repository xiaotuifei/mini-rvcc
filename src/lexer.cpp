// 词法分析
#include "rvcc.hpp"

#include <cctype>
#include <stdexcept>
#include <string>

namespace rvcc {

std::vector<Token> tokenize(std::string_view src) {
    std::vector<Token> tokens;
    size_t i = 0;

    while (i < src.size()) {
        if (std::isspace(static_cast<unsigned char>(src[i]))) {
            ++i;
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(src[i]))) {
            size_t start = i;
            int64_t val = 0;
            while (i < src.size() && std::isdigit(static_cast<unsigned char>(src[i])))
            {
                val = val * 10 + (src[i++] - '0');
            }
            tokens.push_back(Token{TokenKind::Num, src.substr(start, i - start), val, start});
            continue;
        }

        auto push_single = [&](TokenKind kind) {
            tokens.push_back(Token{kind, src.substr(i, 1), 0, i});
            ++i;
        };

        switch (src[i])
        {
        case '+': push_single(TokenKind::Plus); break;
        case '-': push_single(TokenKind::Minus); break;
        case '*': push_single(TokenKind::Star); break;
        case '/': push_single(TokenKind::Slash); break;
        case '(': push_single(TokenKind::LParen); break;
        case ')': push_single(TokenKind::RParen); break;
        case '%': push_single(TokenKind::Percent); break;
        
        default:
            throw std::runtime_error("Lexer error: unexpected char '" + 
                                    std::string(1, src[i]) + "' at pos " +
                                    std::to_string(i));
        }

        
    }

    tokens.push_back({TokenKind::Eof, "", 0, i});
    return tokens;

}

}