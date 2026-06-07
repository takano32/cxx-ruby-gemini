#pragma once

#include "chunk.hpp"
#include "value.hpp"
#include <vector>
#include <print>

namespace ruby {

class VM {
public:
    enum class InterpretResult {
        Ok,
        CompileError,
        RuntimeError
    };

    InterpretResult interpret(Chunk& chunk) {
        chunk_ = &chunk;
        ip_ = chunk_->code.data();
        return run();
    }

private:
    InterpretResult run() {
        for (;;) {
            uint8_t instruction = read_byte();
            switch (static_cast<OpCode>(instruction)) {
                case OpCode::Constant: {
                    Value constant = read_constant();
                    push(constant);
                    break;
                }
                case OpCode::Add: binary_op([](auto a, auto b) { return a + b; }); break;
                case OpCode::Subtract: binary_op([](auto a, auto b) { return a - b; }); break;
                case OpCode::Multiply: binary_op([](auto a, auto b) { return a * b; }); break;
                case OpCode::Divide: binary_op([](auto a, auto b) { return a / b; }); break;
                case OpCode::Negate: {
                    Value val = pop();
                    if (std::holds_alternative<int64_t>(val)) {
                        push(-std::get<int64_t>(val));
                    } else if (std::holds_alternative<double>(val)) {
                        push(-std::get<double>(val));
                    }
                    break;
                }
                case OpCode::Return: {
                    print_value(pop());
                    std::print("\n");
                    return InterpretResult::Ok;
                }
            }
        }
    }

    uint8_t read_byte() { return *ip_++; }
    Value read_constant() { return chunk_->constants[read_byte()]; }

    void push(Value value) { stack_.push_back(value); }
    Value pop() {
        Value val = stack_.back();
        stack_.pop_back();
        return val;
    }

    template<typename Op>
    void binary_op(Op op) {
        Value b = pop();
        Value a = pop();
        if (std::holds_alternative<int64_t>(a) && std::holds_alternative<int64_t>(b)) {
            push(op(std::get<int64_t>(a), std::get<int64_t>(b)));
        } else if (std::holds_alternative<double>(a) && std::holds_alternative<double>(b)) {
            push(op(std::get<double>(a), std::get<double>(b)));
        }
        // Simplified error handling for now
    }

    Chunk* chunk_;
    const uint8_t* ip_;
    std::vector<Value> stack_;
};

} // namespace ruby
