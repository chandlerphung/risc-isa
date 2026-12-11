#ifndef EXECUTION_H
#define EXECUTION_H

#include <vector>
#include <string>
#include <map>
#include "./register.h"
#include "./memory.h"

void execute_instructions(std::vector<Register> &registers, std::vector<std::vector<std::string>>& instruction_set, Memory& memory, std::map<std::string, std::size_t>& symbol_map);

#endif