#include <iostream>
#include <vector>
#include <string>
#include "../include/register.h"
#include "../include/parser.h"
#include "../include/execution.h"
#include "../include/memory.h"

int main(int argc, char* argv[]) {

    std::vector<Register> registers;
    for (int i = 0; i < 8; i++) {
        registers.push_back(Register());
    }

    // stores each instruction line in a vector
    std::vector<std::vector<std::string>> instruction_set;
    instruction_set = parse_instruction(argv[1]);

    for (std::vector<std::string> vec : instruction_set) {
        for (std::string s : vec) {
            std::cout << s << '\n';
        }
    }

    Memory memory;

    //executes each instruction line
    execute_instructions(registers, instruction_set, memory);

    for (Register reg : registers) {
        std::cout << reg << '\n';
    }

    return 0;
}