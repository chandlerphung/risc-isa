#include <iostream>
#include <vector>
#include <string>
#include <map>
#include "../include/register.h"
#include "../include/parser.h"
#include "../include/execution.h"
#include "../include/memory.h"
#include "../include/assembler.h"

int main(int argc, char* argv[]) {

    std::vector<Register> registers;
    for (int i = 0; i < 8; i++) {
        registers.push_back(Register());
    }

    // stores each instruction line in a vector
    std::vector<std::vector<std::string>> instruction_set;
    instruction_set = parse_instruction(argv[1]);

    Memory memory;

    // first pass: find every label before running anything (this is what allows forward branches)
    std::map<std::string, std::size_t> symbol_map = create_symbol_table(instruction_set);

    // second pass: label lines aren't instructions so remove them
    std::erase_if(instruction_set, [](const std::vector<std::string>& line) {
        return line[0].find(':') != std::string::npos;
    });

    //executes each instruction line (also prints registers and branch stats)
    execute_instructions(registers, instruction_set, memory, symbol_map);

    return 0;
}