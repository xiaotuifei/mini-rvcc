// Token、AST节点、AstArena内存池和接口声明
# pragma once
#include <cstddef>
#include <cstdint>
#include <deque>
#include <ostream>
#include <string_view>
#include <vector>

namespace rvcc {

enum class TokenKind {
    Num,
    Plus,
    Minus,
    Star,
    Slash,
    Percent,
    LParen,
    RParen,
    Eof,
};

struct Token {
    TokenKind kind;
    std::string_view text;
    int64_t value = 0;
    size_t pos =0;
};

enum class NodeKind {
    Num,
    Add,
    Sub,
    Mul,
    Div,
    Mod,
    Neg,
};

struct Node {
    NodeKind kind;
    Node* lhs = nullptr;
    Node* rhs = nullptr;
    int64_t value = 0;
};

class AstArena {
public:
    Node* make_num(int64_t val) {
        return &nodes_.emplace_back(Node{NodeKind::Num, nullptr, nullptr, val});
    }

    Node* make_unary(NodeKind kind, Node* operand) {
        return &nodes_.emplace_back(Node{kind, operand, nullptr, 0});
    }

    Node* make_binary(NodeKind kind, Node* lhs, Node* rhs) {
        return &nodes_.emplace_back(Node{kind, lhs, rhs, 0});
    }


private:
    std::deque<Node> nodes_;    
};

std::vector<Token> tokenize(std::string_view src);
Node* parse(const std::vector<Token>& tokens, AstArena& arena);
void codegen(const Node* root, std::ostream& out);

}