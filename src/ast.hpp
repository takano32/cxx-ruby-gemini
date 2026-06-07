#pragma once

#include "lexer.hpp"
#include <memory>
#include <vector>

namespace ruby {

struct BinaryExpr;
struct LiteralExpr;
struct GroupingExpr;
struct UnaryExpr;

struct Visitor {
    virtual ~Visitor() = default;
    virtual std::string visitBinaryExpr(const BinaryExpr& expr) = 0;
    virtual std::string visitLiteralExpr(const LiteralExpr& expr) = 0;
    virtual std::string visitGroupingExpr(const GroupingExpr& expr) = 0;
    virtual std::string visitUnaryExpr(const UnaryExpr& expr) = 0;
};

struct Expr {
    virtual ~Expr() = default;
    virtual std::string accept(Visitor& visitor) = 0;
};

struct BinaryExpr : public Expr {
    Token op;
    std::unique_ptr<Expr> left;
    std::unique_ptr<Expr> right;

    BinaryExpr(Token op, std::unique_ptr<Expr> left, std::unique_ptr<Expr> right)
        : op(op), left(std::move(left)), right(std::move(right)) {}
    
    std::string accept(Visitor& visitor) override { return visitor.visitBinaryExpr(*this); }
};

struct LiteralExpr : public Expr {
    Token value;
    LiteralExpr(Token value) : value(value) {}
    std::string accept(Visitor& visitor) override { return visitor.visitLiteralExpr(*this); }
};

struct GroupingExpr : public Expr {
    std::unique_ptr<Expr> expression;
    GroupingExpr(std::unique_ptr<Expr> expression) : expression(std::move(expression)) {}
    std::string accept(Visitor& visitor) override { return visitor.visitGroupingExpr(*this); }
};

struct UnaryExpr : public Expr {
    Token op;
    std::unique_ptr<Expr> right;
    UnaryExpr(Token op, std::unique_ptr<Expr> right) : op(op), right(std::move(right)) {}
    std::string accept(Visitor& visitor) override { return visitor.visitUnaryExpr(*this); }
};

class AstPrinter : public Visitor {
public:
    std::string print(Expr& expr) {
        return expr.accept(*this);
    }

    std::string visitBinaryExpr(const BinaryExpr& expr) override {
        return parenthesize(std::string(expr.op.lexeme), *expr.left, *expr.right);
    }

    std::string visitLiteralExpr(const LiteralExpr& expr) override {
        if (expr.value.lexeme.empty()) return "nil";
        return std::string(expr.value.lexeme);
    }

    std::string visitGroupingExpr(const GroupingExpr& expr) override {
        return parenthesize("group", *expr.expression);
    }

    std::string visitUnaryExpr(const UnaryExpr& expr) override {
        return parenthesize(std::string(expr.op.lexeme), *expr.right);
    }

private:
    template<typename... Args>
    std::string parenthesize(std::string name, Args&... exprs) {
        std::string res = "(" + name;
        ((res += " " + exprs.accept(*this)), ...);
        res += ")";
        return res;
    }
};

} // namespace ruby
