#include "../include/execution.h"
#include <iostream>
#include <string>
#include <vector>
#include "../include/register.h"
#include "../include/utils.h"
#include "../include/memory.h"

void execute_instructions(std::vector<Register> &registers, std::vector<std::vector<std::string>>& instruction_set, Memory& memory, std::map<std::string, std::size_t>& symbol_map) {

    // initialize the counts
    int branch_count = 0;
    int taken_count = 0;
    int miss_nt = 0;
    int miss_btfn = 0;
    int miss_1_bit = 0;
    int miss_2_bit = 0;

    // branch history tables, 16 entries each (1 bit starts at 0, 2 bit starts at 1)
    std::vector<bool> bht_1_bit(16, false);
    std::vector<int> bht_2_bit(16, 1);

    // instruction set format
    // ["LOAD_I", "R0", 30]

    // pc is the number of the instruction currently executing
    std::size_t pc = 0;

    while (pc < instruction_set.size()) {

        // by default the next instruction is pc + 1, branches and jumps change it
        std::size_t next_pc = pc + 1;
        const std::string& op = instruction_set[pc][0];

        // load_i has rd and imm
        if (op == "LOAD_I") {

            std::string rd = instruction_set[pc][1];
            std::string imm = instruction_set[pc][2];

            remove_character(rd, 'R');

            int dst_reg = std::stoi(rd);
            int imm_value = std::stoi(imm);

            registers[dst_reg].set_register_value(imm_value);
        }

        // add has rd, rs1, rs2
        else if (op == "ADD") {

            std::string rd = instruction_set[pc][1];
            std::string rs1 = instruction_set[pc][2];
            std::string rs2 = instruction_set[pc][3];

            remove_character(rd, 'R');
            remove_character(rs1, 'R');
            remove_character(rs2, 'R');

            int dst_reg = std::stoi(rd);
            int src_reg_1 = std::stoi(rs1);
            int src_reg_2 = std::stoi(rs2);

            int src_reg_1_value = registers[src_reg_1].get_register_value();
            int src_reg_2_value = registers[src_reg_2].get_register_value();

            registers[dst_reg].set_register_value(src_reg_1_value + src_reg_2_value);
        }

        // sub has rd, rs1, rs2
        else if (op == "SUB") {

            std::string rd = instruction_set[pc][1];
            std::string rs1 = instruction_set[pc][2];
            std::string rs2 = instruction_set[pc][3];

            remove_character(rd, 'R');
            remove_character(rs1, 'R');
            remove_character(rs2, 'R');

            int dst_reg = std::stoi(rd);
            int src_reg_1 = std::stoi(rs1);
            int src_reg_2 = std::stoi(rs2);

            int src_reg_1_value = registers[src_reg_1].get_register_value();
            int src_reg_2_value = registers[src_reg_2].get_register_value();

            registers[dst_reg].set_register_value(src_reg_1_value - src_reg_2_value);
        }

        // move has rd, rs
        else if (op == "MOVE") {

            std::string rd = instruction_set[pc][1];
            std::string rs = instruction_set[pc][2];

            remove_character(rd, 'R');
            remove_character(rs, 'R');

            int dst_reg = std::stoi(rd);
            int src_reg = std::stoi(rs);

            int src_reg_value = registers[src_reg].get_register_value();

            registers[dst_reg].set_register_value(src_reg_value);
        }

        // store has rs, imm(rb)
        else if (op == "STORE") {

            std::string rs = instruction_set[pc][1];

            remove_character(rs, 'R');

            int src_reg = std::stoi(rs);
            int imm_value = std::stoi(instruction_set[pc][2]);
            int base_register = get_number_after_character(instruction_set[pc][2], 'R');

            int src_reg_value = registers[src_reg].get_register_value();
            int base_register_value = registers[base_register].get_register_value();

            memory.store_word(src_reg_value, imm_value, base_register_value);
        }

        // load has rd, imm(rb)
        else if (op == "LOAD") {

            std::string rd = instruction_set[pc][1];

            remove_character(rd, 'R');

            int dst_reg = std::stoi(rd);
            int imm_value = std::stoi(instruction_set[pc][2]);
            int base_register = get_number_after_character(instruction_set[pc][2], 'R');

            int base_register_value = registers[base_register].get_register_value();

            int loaded_value = memory.load_word(imm_value, base_register_value);
            registers[dst_reg].set_register_value(loaded_value);
        }

        // store_b has rs, imm(rb)
        else if (op == "STORE_B") {

            std::string rs = instruction_set[pc][1];

            remove_character(rs, 'R');

            int src_reg = std::stoi(rs);
            int imm_value = std::stoi(instruction_set[pc][2]);
            int base_register = get_number_after_character(instruction_set[pc][2], 'R');

            int src_reg_value = registers[src_reg].get_register_value();
            int base_register_value = registers[base_register].get_register_value();

            memory.store_byte(src_reg_value, imm_value, base_register_value);
        }

        // load_b has rd, imm(rb)
        else if (op == "LOAD_B") {

            std::string rd = instruction_set[pc][1];

            remove_character(rd, 'R');

            int dst_reg = std::stoi(rd);
            int imm_value = std::stoi(instruction_set[pc][2]);
            int base_register = get_number_after_character(instruction_set[pc][2], 'R');

            int base_register_value = registers[base_register].get_register_value();

            int loaded_value = memory.load_byte(imm_value, base_register_value);
            registers[dst_reg].set_register_value(loaded_value);
        }

        // jump has a label, always goes there and is never counted as a branch
        else if (op == "JUMP") {
            next_pc = symbol_map.at(instruction_set[pc][1]);
        }

        // beq, bne, blt, bge all have rs1, rs2, label
        else if (op == "BEQ" || op == "BNE" || op == "BLT" || op == "BGE") {

            std::string rs1 = instruction_set[pc][1];
            std::string rs2 = instruction_set[pc][2];
            std::string label = instruction_set[pc][3];

            remove_character(rs1, 'R');
            remove_character(rs2, 'R');

            int rs1_value = registers[std::stoi(rs1)].get_register_value();
            int rs2_value = registers[std::stoi(rs2)].get_register_value();
            std::size_t target = symbol_map.at(label);

            // figure out if the branch is taken
            bool taken = false;
            if (op == "BEQ") taken = (rs1_value == rs2_value);
            if (op == "BNE") taken = (rs1_value != rs2_value);
            if (op == "BLT") taken = (rs1_value < rs2_value);
            if (op == "BGE") taken = (rs1_value >= rs2_value);

            // now compare every predictor's guess with the real outcome
            branch_count += 1;
            std::size_t bht_index = pc % 16;

            if (taken) {
                taken_count += 1;
                // static not taken always guesses not taken
                miss_nt += 1;
            }

            // btfn guesses taken if the target is at or before the branch
            bool backward = (target <= pc);
            if (backward != taken) {
                miss_btfn += 1;
            }

            // 1 bit guesses whatever the last outcome was, then stores the real outcome
            if (bht_1_bit[bht_index] != taken) {
                miss_1_bit += 1;
            }
            bht_1_bit[bht_index] = taken;

            // 2 bit guesses taken if counter >= 2, then moves toward the outcome (stays 0 to 3)
            bool guess_taken_2_bit = (bht_2_bit[bht_index] >= 2);
            if (guess_taken_2_bit != taken) {
                miss_2_bit += 1;
            }
            if (taken && bht_2_bit[bht_index] < 3) {
                bht_2_bit[bht_index] += 1;
            }
            if (!taken && bht_2_bit[bht_index] > 0) {
                bht_2_bit[bht_index] -= 1;
            }

            // taken branches go to the label, otherwise fall through
            if (taken) {
                next_pc = target;
            }
        }

        // stops execution
        else if (op == "HALT") {
            break;
        }

        pc = next_pc;
    }

    for (const Register& reg : registers) {
        std::cout << reg << '\n';
    }

    // prints out the branch stats
    std::cout << "BRANCHES=" << branch_count << '\n';
    std::cout << "TAKEN=" << taken_count << '\n';
    std::cout << "MISS_NT=" << miss_nt << '\n';
    std::cout << "MISS_BTFN=" << miss_btfn << '\n';
    std::cout << "MISS_1BIT=" << miss_1_bit << '\n';
    std::cout << "MISS_2BIT=" << miss_2_bit << '\n';
}