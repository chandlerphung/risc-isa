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
            int result = 0;
        };

        Cycle IF;
        Cycle ID;
        Cycle EX;
        Cycle MEM;
        Cycle WB;

        Pipeline();
        static void pipeline_execution(Pipeline& pipeline, const std::vector<Instruction>& instructions, std::vector<Register>& registers, Memory& memory);
        void ex_stage(std::vector<Register>& registers, Memory& memory);
        void mem_stage(std::vector<Register>& registers, Memory& memory);
        void wb_stage(std::vector<Register>& registers, Memory& memory);

    private:
};

#endif