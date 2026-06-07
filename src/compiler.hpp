#pragma once

#include "ast.hpp"
#include "chunk.hpp"
#include <charconv>

namespace ruby {

class Compiler : public Visitor {
public:
    Compiler(Chunk& chunk) : chunk_(chunk) {}

    void compile(Expr& expr) {
        expr.accept(*this);
        emit_byte(OpCode::Return, 0); // Temporary return
    }

    std::string visitBinaryExpr(const BinaryExpr& expr) override {
        expr.left->accept(*this);
        expr.right->accept(*this);

        switch (expr.op.type) {
            case TokenType::Plus:  emit_byte(OpCode::Add, expr.op.line); break;
            case TokenType::Minus: emit_byte(OpCode::Subtract, expr.op.line); break;
            case TokenType::Star:  emit_byte(OpCode::Multiply, expr.op.line); break;
            case TokenType::Slash: emit_byte(OpCode::Divide, expr.op.line); break;
            default: break;
        }
        return "";
    }

    std::string visitLiteralExpr(const LiteralExpr& expr) override {
        if (expr.value.type == TokenType::Number) {
            int64_t val = 0;
            std::from_chars(expr.value.lexeme.data(), expr.value.lexeme.data() + expr.value.lexeme.size(), val);
            emit_constant(val, expr.value.line);
        } else if (expr.value.type == TokenType::Nil) {
            emit_constant(Nil{}, expr.value.line);
        } else if (expr.value.type == TokenType::True) {
            emit_constant(True{}, expr.value.line);
        } else if (expr.value.type == TokenType::False) {
            emit_constant(False{}, expr.value.line);
        } else if (expr.value.type == TokenType::String) {
            // Remove quotes
            std::string s(expr.value.lexeme.substr(1, expr.value.lexeme.size() - 2));
            emit_constant(s, expr.value.line);
        }
        return "";
    }

    std::string visitGroupingExpr(const GroupingExpr& expr) override {
        expr.expression->accept(*this);
        return "";
    }

    std::string visitUnaryExpr(const UnaryExpr& expr) override {
        expr.right->accept(*this);
        if (expr.op.type == TokenType::Minus) {
            emit_byte(OpCode::Negate, expr.op.line);
        }
        return "";
    }

private:
    void emit_byte(uint8_t byte, int line) { chunk_.write(byte, line); }
    void emit_byte(OpCode op, int line) { chunk_.write(op, line); }

    void emit_constant(Value value, int line) {
        int constant = chunk_.add_constant(value);
        emit_byte(OpCode::Constant, line);
        emit_byte(static_cast<uint8_t>(constant), line);
    }

    Chunk& chunk_;
};

} // namespace ruby
