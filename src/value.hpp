#pragma once

#include <variant>
#include <string>
#include <memory>
#include <vector>
#include <cstdint>
#include <iostream>

namespace ruby {

struct Nil {};
struct True {};
struct False {};

using Value = std::variant<
    Nil,
    True,
    False,
    int64_t,      // Fixnum
    double,       // Float
    std::string,  // String (simplification for now)
    uint64_t      // Symbol (represented as a hash/ID)
>;

inline void print_value(const Value& val) {
    std::visit([](auto&& arg) {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, Nil>) std::cout << "nil";
        else if constexpr (std::is_same_v<T, True>) std::cout << "true";
        else if constexpr (std::is_same_v<T, False>) std::cout << "false";
        else if constexpr (std::is_same_v<T, int64_t>) std::cout << arg;
        else if constexpr (std::is_same_v<T, double>) std::cout << arg;
        else if constexpr (std::is_same_v<T, std::string>) std::cout << "\"" << arg << "\"";
        else if constexpr (std::is_same_v<T, uint64_t>) std::cout << ":" << arg;
    }, val);
}

} // namespace ruby
