#include <iostream>
#include <vector>
#include <string>
#include <map>
#include "../include/register.h"
#include "../include/parser.h"
#include "../include/execution.h"
#include "../include/memory.h"
#include "../include/assembler.h"
#include "../include/instruction.h"

int main(int argc, char* argv[]) {

    std::vector<Register> registers;
    for (int i = 0; i < 8; i++) {
        registers.push_back(Register());
    }

    // stores each instruction line in a vector
    std::vector<std::vector<std::string>> instruction_lines;
    instruction_lines = parse_instruction(argv[1]);

    Memory memory;

    std::map<std::string, std::size_t> symbol_map = create_symbol_table(instruction_lines);

    // for (const auto& [key, value] : symbol_map) {
    //     std::cout << key << value << '\n';
    // }

    std::vector<Instruction> instructions = instuction_lines_to_instructions(instruction_lines, symbol_map);

    //executes each instruction line
    execute_instructions(registers, instructions, memory);

    return 0;
}