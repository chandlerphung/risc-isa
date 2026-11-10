#include "../include/pipeline.h"
#include "../include/instruction.h"
#include <vector>

Pipeline::Pipeline() {}

void Pipeline::pipeline_execution(Pipeline& pipeline, const std::vector<Instruction>& instructions, std::vector<Register>& registers, Memory& memory) {

    std::size_t pc = 0;

    while (true) {

        if (pipeline.WB.instruction.is_valid && pipeline.WB.instruction.op_code == OpCode::HALT) {
            break;
        }

        pipeline.WB.instruction = pipeline.MEM.instruction;
        pipeline.MEM.instruction = pipeline.EX.instruction;
        pipeline.EX.instruction = pipeline.ID.instruction;
        pipeline.ID.instruction = pipeline.IF.instruction;

        if (pc < instructions.size()) {
            pipeline.IF.instruction = instructions[pc];
        }

        pc++;
    }
}