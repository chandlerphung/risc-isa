#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <vector>
#include <map>
#include <string>
#include "register.h"
#include "memory.h"

std::map<std::string, std::size_t> create_symbol_table(std::vector<std::vector<std::string>>& instruction_set);

#endif