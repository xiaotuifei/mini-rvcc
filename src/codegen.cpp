// RISC-V栈式代码生成
#include "rvcc.hpp"

#include <stdexcept>

namespace rvcc {

namespace {

class CodeGen {
public:
    explicit CodeGen(std::ostream& out) : out_(out) {}
    
    void generate(const Node* root) {
        out_ << ".text\n"
             << ".globl main\n"
             << "main:\n";
        gen_expr(root);
        out_  << "  ret\n"; 
    }

private:
    // RISC-V 栈向低地址增长：压栈先 sp -= 8，再把 64 位寄存器 a0 存入内存 0(sp)
    void push() {
        out_ << "   addi sp, sp, -8\n"
             << "   sd a0, 0(sp)\n";
    }

    // 出栈先从 0(sp) 读到目标寄存器，再 sp += 8
    void pop(const char* reg) {
        out_ << "   ld " << reg << ", 0(sp)\n"
             << "   addi sp, sp, 8\n"; 
    }

    void gen_expr(const Node* node) {
        switch (node->kind) {
        case NodeKind::Num:
            out_ << "   li a0, " << node->value << "\n";
            return;
        case NodeKind::Neg:
            gen_expr(node->lhs);
            out_ << "   neg a0, a0\n";
            return;
        default:
            break;
        }

        gen_expr(node->rhs);
        push();
        gen_expr(node->lhs);
        pop("t0");

        switch (node->kind)
        {
        case NodeKind::Add:
            out_ << "   add a0, a0, t0\n";
            break;
        case NodeKind::Sub:
            out_ << "   sub a0, a0, t0\n";
            break;
        case NodeKind::Mul:
            out_ << "   mul a0, a0, t0\n";
            break;
        case NodeKind::Div:
            out_ << "   div a0, a0, t0\n";
            break;
        case NodeKind::Mod:
            out_ << "   rem a0, a0, t0\n";
            break;
        default:
            throw std::runtime_error("CodeGen error: unknown node kind");
        }

    }


    std::ostream& out_;

};


} // namespace

void codegen(const Node* root, std::ostream& out) {
    CodeGen cg(out);
    cg.generate(root);
}


} // namespace rvcc