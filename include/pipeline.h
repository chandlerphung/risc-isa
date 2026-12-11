#ifndef PIPELINE_H
#define PIPELINE_H
#include <cstddef>
#include "./instruction.h"
#include "./register.h"
#include "./memory.h"
#include "./cache.h"
#include <vector>

class Pipeline {

    public:
        struct Cycle {
            Instruction instruction;
            int result = 0;              // ALU result, address, or loaded value
            int store_val = 0;           // data a STORE/STORE_B writes (captured in EX)
            bool predicted_taken = false; // what IF guessed for a conditional branch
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

        // HW4 helpers
        int read_operand(int reg, std::vector<Register>& registers);   // forwarding mux
        bool id_must_stall(const Cycle& d) const;                      // Rule 2
        Cycle fetch(const std::vector<Instruction>& instructions, std::size_t& pc); // Rule 3 (IF)

        int branch_count = 0, taken_count = 0, miss_nt = 0, miss_btfn = 0, miss_1_bit = 0, miss_2_bit = 0;
        std::vector<bool> bht_1_bit = std::vector<bool>(16, false);
        std::vector<int>  bht_2_bit = std::vector<int>(16, 1);
        void update_branch_stats(const Instruction& in, bool taken);
        Cache cache;
    private:
};

#endif