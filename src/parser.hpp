#pragma once

#include "lexer.hpp"
#include "ast.hpp"
#include <vector>
#include <memory>
#include <expected>

namespace ruby {

class Parser {
public:
    explicit Parser(std::vector<Token> tokens) : tokens_(std::move(tokens)) {}

    std::expected<std::unique_ptr<Expr>, std::string> parse() {
        try {
            return expression();
        } catch (const std::string& error) {
            return std::unexpected(error);
        }
    }

private:
    std::vector<Token> tokens_;
    size_t current_ = 0;

    std::unique_ptr<Expr> expression() {
        return equality();
    }

    std::unique_ptr<Expr> equality() {
        auto expr = comparison();
        while (match({TokenType::BangEqual, TokenType::EqualEqual})) {
            Token op = previous();
            auto right = comparison();
            expr = std::make_unique<BinaryExpr>(op, std::move(expr), std::move(right));
        }
        return expr;
    }

    std::unique_ptr<Expr> comparison() {
        auto expr = term();
        while (match({TokenType::Greater, TokenType::GreaterEqual, TokenType::Less, TokenType::LessEqual})) {
            Token op = previous();
            auto right = term();
            expr = std::make_unique<BinaryExpr>(op, std::move(expr), std::move(right));
        }
        return expr;
    }

    std::unique_ptr<Expr> term() {
        auto expr = factor();
        while (match({TokenType::Minus, TokenType::Plus})) {
            Token op = previous();
            auto right = factor();
            expr = std::make_unique<BinaryExpr>(op, std::move(expr), std::move(right));
        }
        return expr;
    }

    std::unique_ptr<Expr> factor() {
        auto expr = unary();
        while (match({TokenType::Slash, TokenType::Star})) {
            Token op = previous();
            auto right = unary();
            expr = std::make_unique<BinaryExpr>(op, std::move(expr), std::move(right));
        }
        return expr;
    }

    std::unique_ptr<Expr> unary() {
        if (match({TokenType::Bang, TokenType::Minus})) {
            Token op = previous();
            auto right = unary();
            return std::make_unique<UnaryExpr>(op, std::move(right));
        }
        return primary();
    }

    std::unique_ptr<Expr> primary() {
        if (match({TokenType::False})) return std::make_unique<LiteralExpr>(previous());
        if (match({TokenType::True})) return std::make_unique<LiteralExpr>(previous());
        if (match({TokenType::Nil})) return std::make_unique<LiteralExpr>(previous());
        if (match({TokenType::Number, TokenType::String})) return std::make_unique<LiteralExpr>(previous());

        if (match({TokenType::LeftParen})) {
            auto expr = expression();
            consume(TokenType::RightParen, "Expect ')' after expression.");
            return std::make_unique<GroupingExpr>(std::move(expr));
        }

        throw std::string("Expect expression.");
    }

    bool match(std::initializer_list<TokenType> types) {
        for (auto type : types) {
            if (check(type)) {
                advance();
                return true;
            }
        }
        return false;
    }

    bool check(TokenType type) {
        if (is_at_end()) return false;
        return peek().type == type;
    }

    Token advance() {
        if (!is_at_end()) current_++;
        return previous();
    }

    bool is_at_end() { return peek().type == TokenType::EndOfFile; }
    Token peek() { return tokens_[current_]; }
    Token previous() { return tokens_[current_ - 1]; }

    Token consume(TokenType type, std::string message) {
        if (check(type)) return advance();
        throw message;
    }
};

} // namespace ruby
