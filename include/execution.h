#ifndef EXECUTION_H
#define EXECUTION_H

#include <vector>
#include <string>
#include "./register.h"
#include "./memory.h"
#include "./assembler.h"

void execute_instructions(std::vector<Register> &registers, std::vector<std::vector<std::string>>& instruction_set, Memory& memory, std::map<std::string, int>& symbol_map);

#endif