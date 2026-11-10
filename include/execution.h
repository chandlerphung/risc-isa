#ifndef EXECUTION_H
#define EXECUTION_H

#include <vector>
#include <string>
#include "./register.h"
#include "./memory.h"
#include "./assembler.h"
#include "./instruction.h"

void execute_instructions(std::vector<Register> &registers, std::vector<Instruction>& instructions, Memory& memory);

#endif