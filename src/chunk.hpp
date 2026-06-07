#pragma once

#include <cstdint>
#include <vector>
#include "value.hpp"

namespace ruby {

enum class OpCode : uint8_t {
    Constant,
    Add,
    Subtract,
    Multiply,
    Divide,
    Negate,
    Return,
};

class Chunk {
public:
    void write(uint8_t byte, int line) {
        code.push_back(byte);
        lines.push_back(line);
    }

    void write(OpCode op, int line) {
        write(static_cast<uint8_t>(op), line);
    }

    int add_constant(Value value) {
        constants.push_back(value);
        return static_cast<int>(constants.size() - 1);
    }

    std::vector<uint8_t> code;
    std::vector<int> lines;
    std::vector<Value> constants;
};

} // namespace ruby
