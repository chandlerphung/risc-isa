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
            // int rs1_value = registers[EX.instruction.rs1].get_register_value();
            // int imm = EX.instruction.imm;
            // EX.result = rs1_value + imm;

            int base_value = registers[EX.instruction.rs2].get_register_value();
            EX.result = base_value + EX.instruction.imm;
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
            // int rs1_value = registers[EX.instruction.rs1].get_register_value();
            // int imm = EX.instruction.imm;
            // EX.result = rs1_value + imm;

            int base_value = registers[EX.instruction.rs2].get_register_value();
            EX.result = base_value + EX.instruction.imm;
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
            update_branch_stats(EX.instruction, EX.instruction.branch_taken);
            break;
        }

        // blt rs1, rs2
        case OpCode::BLT: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int rs2_value = registers[EX.instruction.rs2].get_register_value();
            EX.instruction.branch_taken = (rs1_value < rs2_value);
            update_branch_stats(EX.instruction, EX.instruction.branch_taken);
            break;
        }

        // bne rs1, rs2
        case OpCode::BNE: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int rs2_value = registers[EX.instruction.rs2].get_register_value();
            EX.instruction.branch_taken = (rs1_value != rs2_value);
            update_branch_stats(EX.instruction, EX.instruction.branch_taken);
            break;
        }

        // bge rs1, rs2
        case OpCode::BGE: {
            int rs1_value = registers[EX.instruction.rs1].get_register_value();
            int rs2_value = registers[EX.instruction.rs2].get_register_value();
            EX.instruction.branch_taken = (rs1_value >= rs2_value);
            update_branch_stats(EX.instruction, EX.instruction.branch_taken);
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

void Pipeline::update_branch_stats(const Instruction& in, bool taken) {
    branch_count++;
    std::size_t idx = in.pc % 16;
    bool backward = in.pc >= in.target;

    if (taken) { taken_count++; miss_nt++; }
    if (backward != taken) miss_btfn++;
    if (bht_1_bit[idx] != taken) miss_1_bit++;
    bht_1_bit[idx] = taken;
    if ((bht_2_bit[idx] >= 2) != taken) miss_2_bit++;
    if (taken && bht_2_bit[idx] < 3) bht_2_bit[idx]++;
    if (!taken && bht_2_bit[idx] > 0) bht_2_bit[idx]--;
}

bool Pipeline::hazard_check(const Cycle& consumer, const Cycle& producer) {
    if (!consumer.instruction.is_valid || !producer.instruction.is_valid) return false;
    if (producer.instruction.rd == -1) return false;
    return consumer.instruction.rs1 == producer.instruction.rd ||
           consumer.instruction.rs2 == producer.instruction.rd;
}

void Pipeline::pipeline_execution(Pipeline& pipeline, const std::vector<Instruction>& instructions, std::vector<Register>& registers, Memory& memory) {

    std::size_t pc = 0;
    int cycle_count = 0;
    int instr_count = 0;
    int data_stall_count = 0;
    int ctrl_stall_count = 0;

    while (true) {
        cycle_count++;
        bool hazard = (pipeline.hazard_check(pipeline.ID, pipeline.EX)) || (pipeline.hazard_check(pipeline.ID, pipeline.MEM));

        // WB and MEM should continue with pipeline no matter what
        pipeline.WB = pipeline.MEM;
        pipeline.MEM = pipeline.EX;

        // if there is a hazard with ID -> EX or ID -> MEM then place stall in EX 
        if (hazard) {
            pipeline.EX = Cycle{};
            data_stall_count++;
        } else { // if no hazard continue ahead with pipeline
            pipeline.EX = pipeline.ID;
            pipeline.ID = pipeline.IF;
            pipeline.IF = Cycle{};
            if (pc < instructions.size()) {
                pipeline.IF.instruction = instructions[pc];
                pc++;
            }
        }

        pipeline.wb_stage(registers);
        pipeline.mem_stage(registers, memory);
        pipeline.ex_stage(registers);

        if (pipeline.WB.instruction.is_valid) {
            instr_count++;                    // count before breaking: HALT counts
            if (pipeline.WB.instruction.op_code == OpCode::HALT) {
                break;
            }
        }
        
        if ((pipeline.EX.instruction.branch_taken) && (pipeline.EX.instruction.is_valid)) {
            pipeline.ID = Cycle{};
            pipeline.IF = Cycle{};
            pc = pipeline.EX.instruction.target;
            ctrl_stall_count += 2;
        }   else if (pipeline.ID.instruction.is_valid && pipeline.ID.instruction.op_code == OpCode::JUMP) {
                pipeline.IF = Cycle{};
                pc = pipeline.ID.instruction.target;
                ctrl_stall_count += 1;
            }
    }

    for (Register reg : registers) {
        std::cout << reg << '\n';
    }

    std::cout << "BRANCHES=" << pipeline.branch_count << '\n';
    std::cout << "TAKEN=" << pipeline.taken_count << '\n';
    std::cout << "MISS_NT=" << pipeline.miss_nt << '\n';
    std::cout << "MISS_BTFN=" << pipeline.miss_btfn << '\n';
    std::cout << "MISS_1BIT=" << pipeline.miss_1_bit << '\n';
    std::cout << "MISS_2BIT=" << pipeline.miss_2_bit << '\n';
    std::cout << "CYCLES=" << cycle_count << '\n';
    std::cout << "INSTRS=" << instr_count << '\n';
    std::cout << "DATA_STALLS=" << data_stall_count << '\n';
    std::cout << "CTRL_STALLS=" << ctrl_stall_count << '\n';
}