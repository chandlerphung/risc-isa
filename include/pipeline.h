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
        void ex_stage(std::vector<Register>& registers);
        void mem_stage(std::vector<Register>& registers, Memory& memory);
        void wb_stage(std::vector<Register>& registers);
        bool hazard_check(const Cycle& consumer, const Cycle& producer);
        int branch_count = 0, taken_count = 0, miss_nt = 0, miss_btfn = 0, miss_1_bit = 0, miss_2_bit = 0;
        std::vector<bool> bht_1_bit = std::vector<bool>(16, false);
        std::vector<int>  bht_2_bit = std::vector<int>(16, 1);
        void update_branch_stats(const Instruction& in, bool taken);

    private:
};

#endif