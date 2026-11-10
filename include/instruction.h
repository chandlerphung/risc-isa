#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <vector>
#include <map>
#include <string>

enum class OpCode {
    LOAD_I,
    ADD,
    SUB,
    MOVE,
    STORE,
    LOAD,
    STORE_B,
    LOAD_B,
    JUMP,
    BEQ,
    BLT,
    BNE,
    BGE,
    HALT,
};

struct Instruction {
    OpCode op_code = OpCode::HALT;
    int rd = -1;
    int rs1 = -1;
    int rs2 = -1;
    int imm = -1;
    std::size_t pc = -1;
    std::size_t target = -1;
    bool is_valid = false;
    bool branch_taken = false;
};

OpCode string_to_opcode(const std::string& str);
std::vector<Instruction> instuction_lines_to_instructions(std::vector<std::vector<std::string>>& instruction_lines, std::map<std::string, std::size_t>& symbol_map);

#endif