#include "../include/pipeline.h"
#include "../include/instruction.h"
#include <vector>

Pipeline::Pipeline() {}

void Pipeline::ex_stage(std::vector<Register>& registers, Memory& memory) {
    OpCode opcode = EX.instruction.op_code;

    switch (opcode) {

        // load_i rd, imm
        case OpCode::LOAD_I: {
            break;
        }

        // add rd, rs1, rs2
        case OpCode::ADD: {
            break;
        }

        // sub rd, rs1, rs2
        case OpCode::SUB: {
            break;
        }

        // move rd, rs1
        case OpCode::MOVE: {
            break;
        }

        // store rs1, imm(rb)
        case OpCode::STORE: {
            break;
        }

        // load rd imm(rb)
        case OpCode::LOAD: {
            break;
        }

        // store_b rs, imm(rb)
        case OpCode::STORE_B: {
            break;
        }

        // load_b rd, imm(rb)
        case OpCode::LOAD_B: {
            break;
        }

        // jump L
        case OpCode::JUMP: {
            break;
        }

        // beq rs1, rs2
        case OpCode::BEQ: {
            break;
        }

        // blt rs1, rs2
        case OpCode::BLT: {
            break;
        }

        // bne rs1, rs2
        case OpCode::BNE: {
            break;
        }

        // bge rs1, rs2
        case OpCode::BGE: {
            break;
        }

        // halt
        case OpCode::HALT: {
            break;
        }
        
        default: {
            break;
        }
    }
}

void Pipeline::mem_stage(std::vector<Register>& registers, Memory& memory) {
    OpCode opcode = MEM.instruction.op_code;

    switch (opcode) {

        // load_i rd, imm
        case OpCode::LOAD_I: {
            break;
        }

        // add rd, rs1, rs2
        case OpCode::ADD: {
            break;
        }

        // sub rd, rs1, rs2
        case OpCode::SUB: {
            break;
        }

        // move rd, rs1
        case OpCode::MOVE: {
            break;
        }

        // store rs1, imm(rb)
        case OpCode::STORE: {
            break;
        }

        // load rd imm(rb)
        case OpCode::LOAD: {
            break;
        }

        // store_b rs, imm(rb)
        case OpCode::STORE_B: {
            break;
        }

        // load_b rd, imm(rb)
        case OpCode::LOAD_B: {
            break;
        }

        // jump L
        case OpCode::JUMP: {
            break;
        }

        // beq rs1, rs2
        case OpCode::BEQ: {
            break;
        }

        // blt rs1, rs2
        case OpCode::BLT: {
            break;
        }

        // bne rs1, rs2
        case OpCode::BNE: {
            break;
        }

        // bge rs1, rs2
        case OpCode::BGE: {
            break;
        }

        // halt
        case OpCode::HALT: {
            break;
        }
        
        default: {
            break;
        }
    }
}

void Pipeline::wb_stage(std::vector<Register>& registers, Memory& memory) {
    OpCode opcode = WB.instruction.op_code;

    switch (opcode) {

        // load_i rd, imm
        case OpCode::LOAD_I: {
            break;
        }

        // add rd, rs1, rs2
        case OpCode::ADD: {
            break;
        }

        // sub rd, rs1, rs2
        case OpCode::SUB: {
            break;
        }

        // move rd, rs1
        case OpCode::MOVE: {
            break;
        }

        // store rs1, imm(rb)
        case OpCode::STORE: {
            break;
        }

        // load rd imm(rb)
        case OpCode::LOAD: {
            break;
        }

        // store_b rs, imm(rb)
        case OpCode::STORE_B: {
            break;
        }

        // load_b rd, imm(rb)
        case OpCode::LOAD_B: {
            break;
        }

        // jump L
        case OpCode::JUMP: {
            break;
        }

        // beq rs1, rs2
        case OpCode::BEQ: {
            break;
        }

        // blt rs1, rs2
        case OpCode::BLT: {
            break;
        }

        // bne rs1, rs2
        case OpCode::BNE: {
            break;
        }

        // bge rs1, rs2
        case OpCode::BGE: {
            break;
        }

        // halt
        case OpCode::HALT: {
            break;
        }
        
        default: {
            break;
        }
    }
}

void Pipeline::pipeline_execution(Pipeline& pipeline, const std::vector<Instruction>& instructions, std::vector<Register>& registers, Memory& memory) {

    std::size_t pc = 0;

    while (true) {

        if (pipeline.WB.instruction.is_valid && pipeline.WB.instruction.op_code == OpCode::HALT) {
            break;
        }

        pipeline.WB = pipeline.MEM;
        pipeline.MEM = pipeline.EX;
        pipeline.EX = pipeline.ID;
        pipeline.ID = pipeline.IF;

        if (pc < instructions.size()) {
            pipeline.IF.instruction = instructions[pc];
        }

        pc++;
    }
}