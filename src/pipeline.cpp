#include "../include/pipeline.h"
#include "../include/instruction.h"
#include <vector>
#include <iostream>
#include "../include/cache.h"
#include "../include/memory.h"

Pipeline::Pipeline() {}

// helper functions

// these finish in EX so we can forward them
bool is_alu(OpCode op) {
    return op == OpCode::LOAD_I || op == OpCode::ADD || op == OpCode::SUB || op == OpCode::MOVE;
}

// loads only have their value after MEM
bool is_load(OpCode op) {
    return op == OpCode::LOAD || op == OpCode::LOAD_B;
}

// anything that goes through the data cache
bool is_mem_op(OpCode op) {
    return op == OpCode::LOAD || op == OpCode::STORE || op == OpCode::LOAD_B || op == OpCode::STORE_B;
}

// BEQ BNE BLT BGE
bool is_cond_branch(OpCode op) {
    return op == OpCode::BEQ || op == OpCode::BNE || op == OpCode::BLT || op == OpCode::BGE;
}

// real instruction that writes to reg
bool writes_reg(const Instruction& in, int reg) {
    if (!in.is_valid) return false;
    if (in.rd == -1) return false;
    return in.rd == reg;
}

// does producer write one of the registers consumer reads
bool hits_source(const Instruction& producer, const Instruction& consumer) {
    if (consumer.rs1 != -1 && writes_reg(producer, consumer.rs1)) return true;
    if (consumer.rs2 != -1 && writes_reg(producer, consumer.rs2)) return true;
    return false;
}

// forwarding

// if MEM has an alu instr writing this reg grab its result from there
// if not just read the register file since WB already wrote this cycle
int Pipeline::read_operand(int reg, std::vector<Register>& registers) {
    if (MEM.instruction.is_valid && is_alu(MEM.instruction.op_code) && MEM.instruction.rd == reg) {
        return MEM.result;
    }
    return registers[reg].get_register_value();
}

// stall check in ID

bool Pipeline::id_must_stall(const Cycle& d) const {
    if (!d.instruction.is_valid) return false;

    if (is_cond_branch(d.instruction.op_code)) {
        // branch reads in ID so if EX writes its reg its too late
        if (hits_source(EX.instruction, d.instruction)) return true;
        // load in MEM has no value yet either
        if (is_load(MEM.instruction.op_code) && hits_source(MEM.instruction, d.instruction)) return true;
        return false;
    }

    // everything else only stalls on a load in EX (load use)
    if (is_load(EX.instruction.op_code) && hits_source(EX.instruction, d.instruction)) return true;
    return false;
}

// fetch

// grab instr at pc then move pc
// for branches check the 2 bit counter and if its 2 or 3 go to target
Pipeline::Cycle Pipeline::fetch(const std::vector<Instruction>& instructions, std::size_t& pc) {
    Cycle c;

    // past the end means nothing to fetch
    if (pc >= instructions.size()) {
        return c;
    }

    c.instruction = instructions[pc];

    if (is_cond_branch(c.instruction.op_code) && bht_2_bit[pc % 16] >= 2) {
        c.predicted_taken = true;
        pc = c.instruction.target;
    } else {
        pc = pc + 1;
    }
    return c;
}

// stages

void Pipeline::ex_stage(std::vector<Register>& registers) {

    if (!EX.instruction.is_valid) return;

    OpCode opcode = EX.instruction.op_code;

    switch (opcode) {

        // load_i rd, imm
        case OpCode::LOAD_I: {
            EX.result = EX.instruction.imm;
            break;
        }

        // add rd, rs1, rs2
        case OpCode::ADD: {
            int rs1_value = read_operand(EX.instruction.rs1, registers);
            int rs2_value = read_operand(EX.instruction.rs2, registers);
            EX.result = rs1_value + rs2_value;
            break;
        }

        // sub rd, rs1, rs2
        case OpCode::SUB: {
            int rs1_value = read_operand(EX.instruction.rs1, registers);
            int rs2_value = read_operand(EX.instruction.rs2, registers);
            EX.result = rs1_value - rs2_value;
            break;
        }

        // move rd, rs1
        case OpCode::MOVE: {
            EX.result = read_operand(EX.instruction.rs1, registers);
            break;
        }

        // store rs, imm(rb)
        // rs1 is the data and rs2 is the base
        case OpCode::STORE: {
            EX.store_val = read_operand(EX.instruction.rs1, registers);
            int base_value = read_operand(EX.instruction.rs2, registers);
            EX.result = base_value + EX.instruction.imm;
            break;
        }

        // load rd, imm(rb)
        case OpCode::LOAD: {
            int base_value = read_operand(EX.instruction.rs1, registers);
            EX.result = base_value + EX.instruction.imm;
            break;
        }

        // store_b rs, imm(rb)
        case OpCode::STORE_B: {
            EX.store_val = read_operand(EX.instruction.rs1, registers);
            int base_value = read_operand(EX.instruction.rs2, registers);
            EX.result = base_value + EX.instruction.imm;
            break;
        }

        // load_b rd, imm(rb)
        case OpCode::LOAD_B: {
            int base_value = read_operand(EX.instruction.rs1, registers);
            EX.result = base_value + EX.instruction.imm;
            break;
        }

        // jump branches and halt do nothing here since branches resolve in ID now
        default: {
            break;
        }
    }
}

void Pipeline::mem_stage(std::vector<Register>& registers, Memory& memory) {

    if (!MEM.instruction.is_valid) return;

    OpCode opcode = MEM.instruction.op_code;

    switch (opcode) {

        case OpCode::STORE: {
            memory.store_word(MEM.store_val, MEM.result);
            break;
        }

        case OpCode::LOAD: {
            MEM.result = memory.load_word(MEM.result);
            break;
        }

        case OpCode::STORE_B: {
            memory.store_byte(MEM.store_val, MEM.result);
            break;
        }

        case OpCode::LOAD_B: {
            MEM.result = memory.load_byte(MEM.result);
            break;
        }

        default: {
            break;
        }
    }
}

void Pipeline::wb_stage(std::vector<Register>& registers) {

    if (!WB.instruction.is_valid) return;

    // only instrs with an rd write back (stores branches jump halt have -1)
    if (WB.instruction.rd != -1) {
        int rd_index = WB.instruction.rd;
        registers[rd_index].set_register_value(WB.result);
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

// main loop

void Pipeline::pipeline_execution(Pipeline& pipeline, const std::vector<Instruction>& instructions, std::vector<Register>& registers, Memory& memory) {

    std::size_t pc = 0;   // next pc to fetch
    int cycle_count = 0;
    int instr_count = 0;
    int data_stall_count = 0;
    int ctrl_stall_count = 0;
    int jump_count = 0;
    int mem_stall_count = 0;

    // first instr is already in IF on cycle 1
    pipeline.IF = pipeline.fetch(instructions, pc);

    while (true) {
        cycle_count++;

        // WB goes first so the reg file is written before anything reads
        pipeline.wb_stage(registers);
        if (pipeline.WB.instruction.is_valid) {
            instr_count++;
            // done when HALT is in WB
            if (pipeline.WB.instruction.op_code == OpCode::HALT) {
                break;
            }
        }

        // cache lookup for whatever is in MEM this cycle
        // MEM.result is still the address here (mem_stage overwrites it for loads)
        // WB already ran above so that is the "WB finishes in the first frozen cycle" part
        // the frozen cycles are just extra cycles added before this normal cycle
        // nothing else in the loop runs for them so nothing else changes
        if (pipeline.MEM.instruction.is_valid && is_mem_op(pipeline.MEM.instruction.op_code)) {
            bool is_store = (pipeline.MEM.instruction.op_code == OpCode::STORE ||
                             pipeline.MEM.instruction.op_code == OpCode::STORE_B);
            int extra = pipeline.cache.access(pipeline.MEM.result, is_store);
            cycle_count += extra;
            mem_stall_count += extra;
        }

        // MEM and EX
        pipeline.mem_stage(registers, memory);
        pipeline.ex_stage(registers);

        // ID checks for a stall and if not it resolves branches and jumps
        bool stall = pipeline.id_must_stall(pipeline.ID);
        bool redirect = false;       // squash IF and fetch somewhere else
        std::size_t new_pc = 0;

        if (!stall && pipeline.ID.instruction.is_valid) {

            Instruction in = pipeline.ID.instruction;

            if (is_cond_branch(in.op_code)) {

                int a = pipeline.read_operand(in.rs1, registers);
                int b = pipeline.read_operand(in.rs2, registers);
                bool taken = false;

                if (in.op_code == OpCode::BEQ) taken = (a == b);
                if (in.op_code == OpCode::BNE) taken = (a != b);
                if (in.op_code == OpCode::BLT) taken = (a < b);
                if (in.op_code == OpCode::BGE) taken = (a >= b);

                // counters get updated here in the last cycle of ID
                pipeline.update_branch_stats(in, taken);

                // guessed wrong so squash IF and go to the right spot
                if (taken != pipeline.ID.predicted_taken) {
                    redirect = true;
                    if (taken) {
                        new_pc = in.target;
                    } else {
                        new_pc = in.pc + 1;
                    }
                    ctrl_stall_count++;
                }
            }
            else if (in.op_code == OpCode::JUMP) {
                // jump is never predicted so it always squashes IF
                redirect = true;
                new_pc = in.target;
                ctrl_stall_count++;
                jump_count++;
            }
        }

        // move everything forward
        pipeline.WB = pipeline.MEM;
        pipeline.MEM = pipeline.EX;

        if (stall) {
            // ID and IF stay and EX gets a bubble
            pipeline.EX = Cycle{};
            data_stall_count++;
        } else {
            pipeline.EX = pipeline.ID;

            if (redirect) {
                pipeline.ID = Cycle{};   // whatever was in IF gets squashed
                pc = new_pc;
            } else {
                pipeline.ID = pipeline.IF;
            }
            pipeline.IF = pipeline.fetch(instructions, pc);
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
    std::cout << "JUMPS=" << jump_count << '\n';
    std::cout << "MEM_STALLS=" << mem_stall_count << '\n';
    std::cout << "ACCESSES=" << pipeline.cache.accesses << '\n';
    std::cout << "MISSES=" << pipeline.cache.misses << '\n';
    std::cout << "COMPULSORY=" << pipeline.cache.compulsory << '\n';
    std::cout << "CAPACITY=" << pipeline.cache.capacity << '\n';
    std::cout << "CONFLICT=" << pipeline.cache.conflict << '\n';
    std::cout << "WRITEBACKS=" << pipeline.cache.writebacks << '\n';

}