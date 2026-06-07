#pragma once

#include <string>
#include <string_view>
#include <vector>
#include <variant>
#include <expected>
#include <unordered_map>

namespace ruby {

enum class TokenType {
    // Single-character tokens
    LeftParen, RightParen, LeftBrace, RightBrace,
    Comma, Dot, Minus, Plus, Semicolon, Slash, Star,

    // One or two character tokens
    Bang, BangEqual,
    Equal, EqualEqual,
    Greater, GreaterEqual,
    Less, LessEqual,

    // Literals
    Identifier, String, Number,

    // Keywords
    And, Class, Else, False, Def, For, If, Nil, Or,
    Return, Super, Self, True, Var, While, Do, End,

    EndOfFile,
    Error
};

struct Token {
    TokenType type;
    std::string_view lexeme;
    int line;
};

class Lexer {
public:
    explicit Lexer(std::string_view source) : source_(source) {}

    std::vector<Token> tokenize() {
        std::vector<Token> tokens;
        while (!is_at_end()) {
            start_ = current_;
            auto token_res = scan_token();
            if (token_res) {
                tokens.push_back(*token_res);
            } else if (token_res.error() != "skip") {
                tokens.push_back({TokenType::Error, token_res.error(), line_});
            }
        }
        tokens.push_back({TokenType::EndOfFile, "", line_});
        return tokens;
    }

private:
    std::string_view source_;
    size_t start_ = 0;
    size_t current_ = 0;
    int line_ = 1;

    static const std::unordered_map<std::string_view, TokenType> keywords;

    bool is_at_end() const { return current_ >= source_.size(); }

    char advance() { return source_[current_++]; }
    char peek() const { return is_at_end() ? '\0' : source_[current_]; }
    char peek_next() const {
        if (current_ + 1 >= source_.size()) return '\0';
        return source_[current_ + 1];
    }

    bool match(char expected) {
        if (is_at_end() || source_[current_] != expected) return false;
        current_++;
        return true;
    }

    std::expected<Token, std::string_view> scan_token() {
        char c = advance();
        switch (c) {
            case '(': return make_token(TokenType::LeftParen);
            case ')': return make_token(TokenType::RightParen);
            case '{': return make_token(TokenType::LeftBrace);
            case '}': return make_token(TokenType::RightBrace);
            case ',': return make_token(TokenType::Comma);
            case '.': return make_token(TokenType::Dot);
            case '-': return make_token(TokenType::Minus);
            case '+': return make_token(TokenType::Plus);
            case ';': return make_token(TokenType::Semicolon);
            case '*': return make_token(TokenType::Star);
            case '/': return make_token(TokenType::Slash);
            case '!': return make_token(match('=') ? TokenType::BangEqual : TokenType::Bang);
            case '=': return make_token(match('=') ? TokenType::EqualEqual : TokenType::Equal);
            case '<': return make_token(match('=') ? TokenType::LessEqual : TokenType::Less);
            case '>': return make_token(match('=') ? TokenType::GreaterEqual : TokenType::Greater);
            case ' ':
            case '\r':
            case '\t':
                return std::unexpected("skip");
            case '\n':
                line_++;
                return std::unexpected("skip");
            case '"': return string();
            default:
                if (is_digit(c)) return number();
                if (is_alpha(c)) return identifier();
                return std::unexpected("Unexpected character");
        }
    }

    Token make_token(TokenType type) {
        return {type, source_.substr(start_, current_ - start_), line_};
    }

    bool is_digit(char c) const { return c >= '0' && c <= '9'; }
    bool is_alpha(char c) const {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
    }
    bool is_alphanumeric(char c) const { return is_alpha(c) || is_digit(c); }

    std::expected<Token, std::string_view> number() {
        while (is_digit(peek())) advance();
        if (peek() == '.' && is_digit(peek_next())) {
            advance(); // consume '.'
            while (is_digit(peek())) advance();
        }
        return make_token(TokenType::Number);
    }

    std::expected<Token, std::string_view> string() {
        while (peek() != '"' && !is_at_end()) {
            if (peek() == '\n') line_++;
            advance();
        }
        if (is_at_end()) return std::unexpected("Unterminated string");
        advance(); // consume '"'
        return make_token(TokenType::String);
    }

    std::expected<Token, std::string_view> identifier() {
        while (is_alphanumeric(peek())) advance();
        std::string_view text = source_.substr(start_, current_ - start_);
        auto it = keywords.find(text);
        TokenType type = (it != keywords.end()) ? it->second : TokenType::Identifier;
        return make_token(type);
    }
};

inline const std::unordered_map<std::string_view, TokenType> Lexer::keywords = {
    {"and",    TokenType::And},
    {"class",  TokenType::Class},
    {"else",   TokenType::Else},
    {"false",  TokenType::False},
    {"for",    TokenType::For},
    {"def",    TokenType::Def},
    {"if",     TokenType::If},
    {"nil",    TokenType::Nil},
    {"or",     TokenType::Or},
    {"return", TokenType::Return},
    {"super",  TokenType::Super},
    {"self",   TokenType::Self},
    {"true",   TokenType::True},
    {"var",    TokenType::Var},
    {"while",  TokenType::While},
    {"do",     TokenType::Do},
    {"end",    TokenType::End},
};

} // namespace ruby
