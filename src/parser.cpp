// 递归下降语法分析(处理+ - * / () 一元正负号)
#include "rvcc.hpp"

#include <stdexcept>
#include <string>

namespace rvcc {
namespace{

class Parser {
public:
    Parser(const std::vector<Token>& tokens, AstArena& arena) : tokens_(tokens), arena_(arena) {}

    // expr = add
    Node* parse_expr() {return parse_add();}

    void expect_eof() const {
        if(peek().kind != TokenKind::Eof) {
            throw std::runtime_error("Parse error: unexpected trailing token '" +
                                    std::string(peek().text));
        }
    }

private:
    const Token& peek() const {return tokens_[pos_]; }    
    const Token& advance() {return tokens_[pos_++]; }

    bool match(TokenKind kind) {
        if (peek().kind == kind) {
            ++pos_; 
            return true;
        }
        return false;
    }

    void expect(TokenKind kind, const char* what) {
        if (!match(kind)) {
            throw std::runtime_error(std::string("Parse error: expected ") + what +
                                                " at pos " + std::to_string(peek().pos));
        }
    }

    // add = mul ( ("+" | "-") mul )*
    Node* parse_add() {
        Node* node = parse_mul();
        while (true) {
            if (match(TokenKind::Plus)) {
                node = arena_.make_binary(NodeKind::Add, node, parse_mul());
            } else if (match(TokenKind::Minus)) {
                node = arena_.make_binary(NodeKind::Sub, node, parse_mul());
            } else {
                return node;
            }
        }
    }

    // mul = unary ( ("*" | "/" | "%") unary )*
    Node* parse_mul() {
        Node* node = parse_unary();
        while(true) {
            if (match(TokenKind::Star)) {
                node = arena_.make_binary(NodeKind::Mul, node, parse_unary());
            } else if (match(TokenKind::Slash)) {
                node = arena_.make_binary(NodeKind::Div, node, parse_unary());
            } else if (match(TokenKind::Percent)) {
                node = arena_.make_binary(NodeKind::Mod, node, parse_unary());
            }
            else {
                return node;
            }
        }
    }

    // unary = ("+" | "-") unary | primary
    Node* parse_unary() {
        if (match(TokenKind::Plus)) return parse_unary();
        if (match(TokenKind::Minus)) return arena_.make_unary(NodeKind::Neg, parse_unary());
        return parse_primary();
    }

    // primary = NUM | "(" expr ")"
    Node* parse_primary() {
        if (match(TokenKind::LParen)) {
            Node* node = parse_expr();
            expect(TokenKind::RParen, "')'");
            return node;
        }

        if(peek().kind == TokenKind::Num) {
            return arena_.make_num(advance().value);
        }
        throw std::runtime_error("Parse error: expected number or '(' at pos " +
                                std::to_string(peek().pos));
    }

    const std::vector<Token>& tokens_;
    AstArena& arena_;
    size_t pos_ = 0;

};


} // namespace

Node* parse(const std::vector<Token>& tokens, AstArena& arena) {
    Parser p(tokens, arena);
    Node* root = p.parse_expr();
    p.expect_eof();
    return root;
}

} // namespace rvcc