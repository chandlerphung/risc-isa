#ifndef PIPELINE_H
#define PIPELINE_H
#include <cstddef>
#include "./instruction.h"
#include "./register.h"
#include "./memory.h"
#include <vector>

class Pipeline {

    public:
    
        struct Cycle {
            Instruction instruction;
            int result;
        };

        Cycle IF, ID, EX, MEM, WB;
        static void pipeline_execution(Pipeline& pipeline, const std::vector<Instruction>& instructions, std::vector<Register>& registers, Memory& memory);
        Pipeline();

    private:
};

#endif