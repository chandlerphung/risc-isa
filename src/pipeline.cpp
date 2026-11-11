#include "../include/pipeline.h"
#include "../include/instruction.h"
#include <vector>
#include <iostream>
#include "../include/memory.h"

Pipeline::Pipeline() {}

void Pipeline::ex_stage(std::vector<Register>& registers) {
    
    OpCode opcode = EX.instruction.op_code;

    switch (opcode) {

        // load_i rd, imm
        case OpCode::LOAD_I: {
            EX.result = EX.instruction.imm;
            break;
        }

        // add rd, rs1, rs2
        case OpCode::ADD: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int rs2_value = registers[EX.instruction.rs2].get_register_value();
            EX.result = rs1_value + rs2_value;
            break;
        }

        // sub rd, rs1, rs2
        case OpCode::SUB: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int rs2_value = registers[EX.instruction.rs2].get_register_value();
            EX.result = rs1_value - rs2_value;
            break;
        }

        // move rd, rs1
        case OpCode::MOVE: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            EX.result = rs1_value;
            break;
        }

        // store rs1, imm(rb)
        case OpCode::STORE: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int imm = EX.instruction.imm;
            EX.result = rs1_value + imm;
            break;
        }

        // load rd imm(rb)
        case OpCode::LOAD: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int imm = EX.instruction.imm;
            EX.result = rs1_value + imm;
            break;
        }

        // store_b rs, imm(rb)
        case OpCode::STORE_B: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int imm = EX.instruction.imm;
            EX.result = rs1_value + imm;
            break;
        }

        // load_b rd, imm(rb)
        case OpCode::LOAD_B: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int imm = EX.instruction.imm;
            EX.result = rs1_value + imm;
            break;
        }

        // jump L
        case OpCode::JUMP: {
            int target = EX.instruction.target;
            EX.result = target;
            break;
        }

        // beq rs1, rs2
        case OpCode::BEQ: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int rs2_value = registers[EX.instruction.rs2].get_register_value();
            EX.instruction.branch_taken = (rs1_value == rs2_value);
            break;
        }

        // blt rs1, rs2
        case OpCode::BLT: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int rs2_value = registers[EX.instruction.rs2].get_register_value();
            EX.instruction.branch_taken = (rs1_value < rs2_value);
            break;
        }

        // bne rs1, rs2
        case OpCode::BNE: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int rs2_value = registers[EX.instruction.rs2].get_register_value();
            EX.instruction.branch_taken = (rs1_value != rs2_value);
            break;
        }

        // bge rs1, rs2
        case OpCode::BGE: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int rs2_value = registers[EX.instruction.rs2].get_register_value();
            EX.instruction.branch_taken = (rs1_value >= rs2_value);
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
            int rs1_value = registers[MEM.instruction.rs1].get_register_value();
            memory.store_word(rs1_value, MEM.result);
            break;
        }

        // load rd imm(rb)
        case OpCode::LOAD: {
            MEM.result = memory.load_word(MEM.result);
            break;
        }

        // store_b rs, imm(rb)
        case OpCode::STORE_B: {
            int rs1_value = registers[MEM.instruction.rs1].get_register_value();
            memory.store_byte(rs1_value, MEM.result);
            break;
        }

        // load_b rd, imm(rb)
        case OpCode::LOAD_B: {
            MEM.result = memory.load_byte(MEM.result);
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

void Pipeline::wb_stage(std::vector<Register>& registers) {
    OpCode opcode = WB.instruction.op_code;

    switch (opcode) {

        // load_i rd, imm
        case OpCode::LOAD_I: {
            int rd_index = WB.instruction.rd;
            registers[rd_index].set_register_value(WB.result);
            break;
        }

        // add rd, rs1, rs2
        case OpCode::ADD: {
            int rd_index = WB.instruction.rd;
            registers[rd_index].set_register_value(WB.result);
            break;
        }

        // sub rd, rs1, rs2
        case OpCode::SUB: {
            int rd_index = WB.instruction.rd;
            registers[rd_index].set_register_value(WB.result);
            break;
        }

        // move rd, rs1
        case OpCode::MOVE: {
            int rd_index = WB.instruction.rd;
            registers[rd_index].set_register_value(WB.result);
            break;
        }

        // store rs1, imm(rb)
        case OpCode::STORE: {
            break;
        }

        // load rd imm(rb)
        case OpCode::LOAD: {
            int rd_index = WB.instruction.rd;
            registers[rd_index].set_register_value(WB.result);
            break;
        }

        // store_b rs, imm(rb)
        case OpCode::STORE_B: {
            break;
        }

        // load_b rd, imm(rb)
        case OpCode::LOAD_B: {
            int rd_index = WB.instruction.rd;
            registers[rd_index].set_register_value(WB.result);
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
    int cycle_count = 0;
    int instr_count = 0;
    int data_stall_count = 0;
    int ctrl_stall_count = 0;

    while (true) {

        pipeline.WB = pipeline.MEM;
        pipeline.MEM = pipeline.EX;
        pipeline.EX = pipeline.ID;
        pipeline.ID = pipeline.IF;

        pipeline.IF = Cycle{};
        if (pc < instructions.size()) {
            pipeline.IF.instruction = instructions[pc];
            pc++;
        }

        pipeline.ex_stage(registers);
        pipeline.mem_stage(registers, memory);
        pipeline.wb_stage(registers);

        if (pipeline.EX.instruction.branch_taken) {
            pc = pipeline.EX.instruction.target;
        }

        if ((pipeline.WB.instruction.op_code == OpCode::HALT) && pipeline.WB.instruction.is_valid) {
            break;
        }
    }

    for (Register reg : registers) {
        std::cout << reg << '\n';
    }

    std::cout << "CYCLES=" << cycle_count << '\n';
    std::cout << "INSTRS=" << instr_count << '\n';
    std::cout << "DATA_STALLS=" << data_stall_count << '\n';
    std::cout << "CTRL_STALLS=" << ctrl_stall_count << '\n';
}