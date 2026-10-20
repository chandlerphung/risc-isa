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

    std::map<std::string, int> symbol_map = create_symbol_table(instruction_set);

    // for (const auto& [key, value] : symbol_map) {
    //     std::cout << key << value << '\n';
    // }

    //executes each instruction line
    execute_instructions(registers, instruction_set, memory, symbol_map);

    for (Register reg : registers) {
        std::cout << reg << '\n';
    }

    

    return 0;
}