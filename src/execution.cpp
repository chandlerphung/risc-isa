#include "../include/execution.h"
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include "../include/register.h"
#include "../include/utils.h"
#include "../include/memory.h"
#include "../include/assembler.h"
#include "../include/instruction.h"

void execute_instructions(std::vector<Register> &registers, std::vector<Instruction>& instructions, Memory& memory) {

    // initalize the counts
    int branch_count = 0;
    int taken_count = 0;
    int miss_nt = 0;
    int miss_btfn = 0;
    int miss_1_bit = 0;
    int miss_2_bit = 0;
    
    // create branch history tables
    std::vector<bool> bht_1_bit(16, false); 
    std::vector<int> bht_2_bit(16, 1); 

    // instruction set format
    // ["LOAD_I", "R0", 30]

    for (size_t pc = 0; pc < instructions.size(); pc++) {

        switch (instructions[pc].op_code) {
            
        case OpCode::LOAD_I: {
            Instruction instruction = instructions[pc];
            int rd = instruction.rd;
            int imm = instruction.imm;

            registers[rd].set_register_value(imm);
            break;
        }

        case OpCode::ADD: {
            Instruction instruction = instructions[pc];
            int rd = instruction.rd;
            int rs1 = instruction.rs1;
            int rs2 = instruction.rs2;

            int rs1_value = registers[rs1].get_register_value();
            int rs2_value = registers[rs2].get_register_value();

            registers[rd].set_register_value(rs1_value + rs2_value);
            break;
        }

        case OpCode::SUB: {
            Instruction instruction = instructions[pc];
            int rd = instruction.rd;
            int rs1 = instruction.rs1;
            int rs2 = instruction.rs2;

            int rs1_value = registers[rs1].get_register_value();
            int rs2_value = registers[rs2].get_register_value();

            registers[rd].set_register_value(rs1_value - rs2_value);
            break;
        }

        case OpCode::MOVE: {
            Instruction instruction = instructions[pc];
            int rd = instruction.rd;
            int rs1 = instruction.rs1;

            int rs1_value = registers[rs1].get_register_value();

            registers[rd].set_register_value(rs1_value);
            break;
        }

        case OpCode::STORE: {
            Instruction instruction = instructions[pc];
            int rs1 = instruction.rs1;
            int imm = instruction.imm;
            int rs2 = instruction.rs2;

            int rs1_value = registers[rs1].get_register_value();
            int rs2_value = registers[rs2].get_register_value();

            // memory.store_word(rs1_value, imm, rs2_value);
            break;
        }

        case OpCode::LOAD: {
            Instruction instruction = instructions[pc];
            int rd = instruction.rd;
            int imm = instruction.imm;
            int rs1 = instruction.rs1;

            int rs1_value = registers[rs1].get_register_value();
            // int loaded_value = memory.load_word(imm, rs1_value);
            // registers[rd].set_register_value(loaded_value);
            break;
        }

        case OpCode::STORE_B: {
            Instruction instruction = instructions[pc];
            int rs1 = instruction.rs1;
            int imm = instruction.imm;
            int rs2 = instruction.rs2;

            int rs1_value = registers[rs1].get_register_value();
            int rs2_value = registers[rs2].get_register_value();

            // memory.store_byte(rs1_value, imm, rs2_value);
            break;
        }

        case OpCode::LOAD_B: {
            Instruction instruction = instructions[pc];
            int rd = instruction.rd;
            int imm = instruction.imm;
            int rs1 = instruction.rs1;

            int rs1_value = registers[rs1].get_register_value();
            // int loaded_value = memory.load_byte(imm, rs1_value);
            // registers[rd].set_register_value(loaded_value);
            break;
        }

        case OpCode::JUMP: {
            Instruction instruction = instructions[pc];
            pc = instruction.pc;
            break;
        }

        case OpCode::BEQ: {
            Instruction instruction = instructions[pc];

            int rs1 = instruction.rs1;
            int rs2 = instruction.rs2;

            int rs1_value = registers[rs1].get_register_value();
            int rs2_value = registers[rs2].get_register_value();

            branch_count += 1;

            if ((pc >= instruction.pc) && !(rs1_value == rs2_value)) {
                miss_btfn += 1;
            }

            if (rs1_value == rs2_value) {

                // increment counts
                taken_count += 1;
                miss_nt += 1;

                // grab bht_index and check bht value if false then swap and increment miss
                int bht_index = static_cast<int>(pc) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == false) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = true;
                }

                // grab value of bht 2 and if < 2 (0,1) then increment miss
                int bht_2_value = bht_2_bit[bht_index];

                if (bht_2_value < 2) {
                    miss_2_bit += 1;
                }

                // if value is < 3 increment value (max is 3)
                if (bht_2_value < 3) {
                    bht_2_bit[bht_index] += 1;
                }

                // checks if current instruction is less than or equal to the label's position
                // and since this si taken branch then increment becasue the misprediction is if
                // the branch is backwards
                if (pc < instruction.pc) {
                    miss_btfn += 1;
                }
                // sets i to label index
                pc = instruction.pc;
            } else {
                // checks bht index if it is true as the branch is NOT TAKEN
                // if bht was true it is swapped and miss is incremented
                int bht_index = static_cast<int>(pc) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == true) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = false;
                }

                // opposite case for branch not being taken
                // checks the value in bht_2
                int bht_2_value = bht_2_bit[bht_index];

                // if value guesses taken then miss is incremented
                if (bht_2_value >= 2) {
                    miss_2_bit += 1;
                }

                // decrements if value is > 0 (0 is min)
                if (bht_2_bit[bht_index] > 0) {
                    bht_2_bit[bht_index] -= 1;
                }
            }
            break;
        }

        case OpCode::BLT: {
            Instruction instruction = instructions[pc];

            int rs1 = instruction.rs1;
            int rs2 = instruction.rs2;

            int rs1_value = registers[rs1].get_register_value();
            int rs2_value = registers[rs2].get_register_value();

            branch_count += 1;

            if ((pc >= instruction.pc) && !(rs1_value < rs2_value)) {
                miss_btfn += 1;
            }

            if (rs1_value < rs2_value) {

                // increment counts
                taken_count += 1;
                miss_nt += 1;

                // grab bht_index and check bht value if false then swap and increment miss
                int bht_index = static_cast<int>(pc) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == false) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = true;
                }

                // grab value of bht 2 and if < 2 (0,1) then increment miss
                int bht_2_value = bht_2_bit[bht_index];

                if (bht_2_value < 2) {
                    miss_2_bit += 1;
                }

                // if value is < 3 increment value (max is 3)
                if (bht_2_value < 3) {
                    bht_2_bit[bht_index] += 1;
                }

                // checks if current instruction is less than or equal to the label's position
                // and since this si taken branch then increment becasue the misprediction is if
                // the branch is backwards
                if (pc < instruction.pc) {
                    miss_btfn += 1;
                }
                // sets i to label index
                pc = instruction.pc;
            } else {
                // checks bht index if it is true as the branch is NOT TAKEN
                // if bht was true it is swapped and miss is incremented
                int bht_index = static_cast<int>(pc) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == true) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = false;
                }

                // opposite case for branch not being taken
                // checks the value in bht_2
                int bht_2_value = bht_2_bit[bht_index];

                // if value guesses taken then miss is incremented
                if (bht_2_value >= 2) {
                    miss_2_bit += 1;
                }

                // decrements if value is > 0 (0 is min)
                if (bht_2_bit[bht_index] > 0) {
                    bht_2_bit[bht_index] -= 1;
                }
            }
            break;
        }

        case OpCode::BNE: {
            Instruction instruction = instructions[pc];

            int rs1 = instruction.rs1;
            int rs2 = instruction.rs2;

            int rs1_value = registers[rs1].get_register_value();
            int rs2_value = registers[rs2].get_register_value();

            branch_count += 1;

            if ((pc >= instruction.pc) && !(rs1_value != rs2_value)) {
                miss_btfn += 1;
            }

            if (rs1_value != rs2_value) {

                // increment counts
                taken_count += 1;
                miss_nt += 1;

                // grab bht_index and check bht value if false then swap and increment miss
                int bht_index = static_cast<int>(pc) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == false) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = true;
                }

                // grab value of bht 2 and if < 2 (0,1) then increment miss
                int bht_2_value = bht_2_bit[bht_index];

                if (bht_2_value < 2) {
                    miss_2_bit += 1;
                }

                // if value is < 3 increment value (max is 3)
                if (bht_2_value < 3) {
                    bht_2_bit[bht_index] += 1;
                }

                // checks if current instruction is less than or equal to the label's position
                // and since this si taken branch then increment becasue the misprediction is if
                // the branch is backwards
                if (pc < instruction.pc) {
                    miss_btfn += 1;
                }
                // sets i to label index
                pc = instruction.pc;
            } else {
                // checks bht index if it is true as the branch is NOT TAKEN
                // if bht was true it is swapped and miss is incremented
                int bht_index = static_cast<int>(pc) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == true) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = false;
                }

                // opposite case for branch not being taken
                // checks the value in bht_2
                int bht_2_value = bht_2_bit[bht_index];

                // if value guesses taken then miss is incremented
                if (bht_2_value >= 2) {
                    miss_2_bit += 1;
                }

                // decrements if value is > 0 (0 is min)
                if (bht_2_bit[bht_index] > 0) {
                    bht_2_bit[bht_index] -= 1;
                }
            }
            break;
        }

        case OpCode::BGE: {
            Instruction instruction = instructions[pc];

            int rs1 = instruction.rs1;
            int rs2 = instruction.rs2;

            int rs1_value = registers[rs1].get_register_value();
            int rs2_value = registers[rs2].get_register_value();

            branch_count += 1;

            if ((pc >= instruction.pc) && !(rs1_value >= rs2_value)) {
                miss_btfn += 1;
            }

            if (rs1_value >= rs2_value) {

                // increment counts
                taken_count += 1;
                miss_nt += 1;

                // grab bht_index and check bht value if false then swap and increment miss
                int bht_index = static_cast<int>(pc) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == false) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = true;
                }

                // grab value of bht 2 and if < 2 (0,1) then increment miss
                int bht_2_value = bht_2_bit[bht_index];

                if (bht_2_value < 2) {
                    miss_2_bit += 1;
                }

                // if value is < 3 increment value (max is 3)
                if (bht_2_value < 3) {
                    bht_2_bit[bht_index] += 1;
                }

                // checks if current instruction is less than or equal to the label's position
                // and since this si taken branch then increment becasue the misprediction is if
                // the branch is backwards
                if (pc < instruction.pc) {
                    miss_btfn += 1;
                }
                // sets i to label index
                pc = instruction.pc;
            } else {
                // checks bht index if it is true as the branch is NOT TAKEN
                // if bht was true it is swapped and miss is incremented
                int bht_index = static_cast<int>(pc) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == true) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = false;
                }

                // opposite case for branch not being taken
                // checks the value in bht_2
                int bht_2_value = bht_2_bit[bht_index];

                // if value guesses taken then miss is incremented
                if (bht_2_value >= 2) {
                    miss_2_bit += 1;
                }

                // decrements if value is > 0 (0 is min)
                if (bht_2_bit[bht_index] > 0) {
                    bht_2_bit[bht_index] -= 1;
                }
            }
            break;
        }

        case OpCode::HALT: {
            break;
        }
        
        default:
            break;
        }
    }

    for (Register reg : registers) {
        std::cout << reg << '\n';
    }

    // prints out misprediction counts
    std::cout << "BRANCHES=" << branch_count << '\n';
    std::cout << "TAKEN=" << taken_count << '\n';
    std::cout << "MISS_NT=" << miss_nt << '\n';
    std::cout << "MISS_BTFN=" << miss_btfn << '\n';
    std::cout << "MISS_1BIT=" << miss_1_bit << '\n';
    std::cout << "MISS_2BIT=" << miss_2_bit << '\n';
}