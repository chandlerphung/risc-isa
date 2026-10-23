#include "../include/execution.h"
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include "../include/register.h"
#include "../include/utils.h"
#include "../include/memory.h"
#include "../include/assembler.h"

void execute_instructions(std::vector<Register> &registers, std::vector<std::vector<std::string>>& instruction_set, Memory& memory, std::map<std::string, int>& symbol_map) {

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

    for (size_t i = 0; i < instruction_set.size(); i++) {
    
        // load_i has rd and imm
        if (instruction_set[i][0] == "LOAD_I") {

            std::string rd = instruction_set[i][1];
            std::string imm = instruction_set[i][2];

            remove_character(rd, 'R');

            int dst_reg = std::stoi(rd);
            int imm_value = std::stoi(imm);

            registers[dst_reg].set_register_value(imm_value);
        }

        // add has rd, rs1, rs2
        else if (instruction_set[i][0] == "ADD") {

            std::string rd = instruction_set[i][1];
            std::string rs1 = instruction_set[i][2];
            std::string rs2 = instruction_set[i][3];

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
        else if (instruction_set[i][0] == "SUB") {

            std::string rd = instruction_set[i][1];
            std::string rs1 = instruction_set[i][2];
            std::string rs2 = instruction_set[i][3];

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
        else if (instruction_set[i][0] == "MOVE") {

            std::string rd = instruction_set[i][1];
            std::string rs = instruction_set[i][2];

            remove_character(rd, 'R');
            remove_character(rs, 'R');

            int dst_reg = std::stoi(rd);
            int src_reg = std::stoi(rs);

            int src_reg_value = registers[src_reg].get_register_value();

            registers[dst_reg].set_register_value(src_reg_value);
        }

        // store has rs, imm(rb)
        else if (instruction_set[i][0] == "STORE") {
            
            std::string rs = instruction_set[i][1];

            remove_character(rs, 'R');

            int src_reg = std::stoi(rs);
            int imm_value = std::stoi(instruction_set[i][2]);
            int base_register = get_number_after_character(instruction_set[i][2], 'R');

            int src_reg_value = registers[src_reg].get_register_value();
            int base_register_value = registers[base_register].get_register_value();

            memory.store_word(src_reg_value, imm_value, base_register_value);
        }

        // load has rd, imm(rb)
        else if (instruction_set[i][0] == "LOAD") {
            
            std::string rd = instruction_set[i][1];

            remove_character(rd, 'R');

            int dst_reg = std::stoi(rd);
            int imm_value = std::stoi(instruction_set[i][2]);
            int base_register = get_number_after_character(instruction_set[i][2], 'R');

            int base_register_value = registers[base_register].get_register_value();

            int loaded_value = memory.load_word(imm_value, base_register_value);
            registers[dst_reg].set_register_value(loaded_value);
        }

        // store_b has rs, imm(rb)
        else if (instruction_set[i][0] == "STORE_B") {
            
            std::string rs = instruction_set[i][1];

            remove_character(rs, 'R');

            int src_reg = std::stoi(rs);
            int imm_value = std::stoi(instruction_set[i][2]);
            int base_register = get_number_after_character(instruction_set[i][2], 'R');

            int src_reg_value = registers[src_reg].get_register_value();
            int base_register_value = registers[base_register].get_register_value();

            memory.store_byte(src_reg_value, imm_value, base_register_value);
        }

        // load_b has rd, imm(rb)
        else if (instruction_set[i][0] == "LOAD_B") {
            
            std::string rd = instruction_set[i][1];

            remove_character(rd, 'R');

            int dst_reg = std::stoi(rd);
            int imm_value = std::stoi(instruction_set[i][2]);
            int base_register = get_number_after_character(instruction_set[i][2], 'R');

            int base_register_value = registers[base_register].get_register_value();

            int loaded_value = memory.load_byte(imm_value, base_register_value);
            registers[dst_reg].set_register_value(loaded_value);
        }

        // jump has L
        else if (instruction_set[i][0] == "JUMP") {
            std::string label = instruction_set[i][1];

            auto it = symbol_map.find(label);
                if (it != symbol_map.end()) {
                    i = it->second;
                }
        }

        // beq has rs1, rs2, L
        else if (instruction_set[i][0] == "BEQ") {
            std::string rs1 = instruction_set[i][1];
            std::string rs2 = instruction_set[i][2];
            std::string label = instruction_set[i][3];

            remove_character(rs1, 'R');
            remove_character(rs2, 'R');

            int src_reg_1 = std::stoi(rs1);
            int src_reg_2 = std::stoi(rs2);

            int src_reg_value_1 = registers[src_reg_1].get_register_value();
            int src_reg_value_2 = registers[src_reg_2].get_register_value();

            // counts branch
            branch_count += 1;

            // used to count mispredictions on BRANCH TAKEN FORWARD NOT
            // if instruction is PAST the label instruction AND the branch is NOT TAKEN then increment
            auto it = symbol_map.find(label);
            if (it != symbol_map.end()) {
                if ((static_cast<int>(i) >= it->second) && !(src_reg_value_1 == src_reg_value_2)) {
                    miss_btfn += 1;
                }
            }

            // BRANCH IS TAKEN
            if (src_reg_value_1 == src_reg_value_2) {

                // increment counts
                taken_count += 1;
                miss_nt += 1;

                // grab bht_index and check bht value if false then swap and increment miss
                int bht_index = static_cast<int>(i) % 16;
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
                auto it = symbol_map.find(label);
                if (it != symbol_map.end()) {
                    if (static_cast<int>(i) <= it->second) {
                        miss_btfn += 1;
                    }
                    // sets i to label index
                    i = it->second;
                }
            } else {
                // checks bht index if it is true as the branch is NOT TAKEN
                // if bht was true it is swapped and miss is incremented
                int bht_index = static_cast<int>(i) % 16;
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
        }

        // blt has rs1, rs2, L
        else if (instruction_set[i][0] == "BLT") {
            std::string rs1 = instruction_set[i][1];
            std::string rs2 = instruction_set[i][2];
            std::string label = instruction_set[i][3];

            remove_character(rs1, 'R');
            remove_character(rs2, 'R');

            int src_reg_1 = std::stoi(rs1);
            int src_reg_2 = std::stoi(rs2);

            int src_reg_value_1 = registers[src_reg_1].get_register_value();
            int src_reg_value_2 = registers[src_reg_2].get_register_value();

            branch_count += 1;

            auto it = symbol_map.find(label);
            if (it != symbol_map.end()) {
                if ((static_cast<int>(i) >= it->second) && !(src_reg_value_1 < src_reg_value_2)) {
                    miss_btfn += 1;
                }
            }

            if (src_reg_value_1 < src_reg_value_2) {
                taken_count += 1;
                miss_nt += 1;

                int bht_index = static_cast<int>(i) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == false) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = true;
                }

                int bht_2_value = bht_2_bit[bht_index];

                if (bht_2_value < 2) {
                    miss_2_bit += 1;
                }

                if (bht_2_value < 3) {
                    bht_2_bit[bht_index] += 1;
                }

                auto it = symbol_map.find(label);
                if (it != symbol_map.end()) {
                    if (static_cast<int>(i) <= it->second) {
                        miss_btfn += 1;
                    }
                    i = it->second;
                }
            } else {
                int bht_index = static_cast<int>(i) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == true) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = false;
                }

                int bht_2_value = bht_2_bit[bht_index];

                if (bht_2_value >= 2) {
                    miss_2_bit += 1;
                }

                if (bht_2_bit[bht_index] > 0) {
                    bht_2_bit[bht_index] -= 1;
                }
            }
        }

        // bne has rs1, rs2, L
        else if (instruction_set[i][0] == "BNE") {
            std::string rs1 = instruction_set[i][1];
            std::string rs2 = instruction_set[i][2];
            std::string label = instruction_set[i][3];

            remove_character(rs1, 'R');
            remove_character(rs2, 'R');

            int src_reg_1 = std::stoi(rs1);
            int src_reg_2 = std::stoi(rs2);

            int src_reg_value_1 = registers[src_reg_1].get_register_value();
            int src_reg_value_2 = registers[src_reg_2].get_register_value();

            branch_count += 1;

            auto it = symbol_map.find(label);
            if (it != symbol_map.end()) {
                if ((static_cast<int>(i) >= it->second) && !(src_reg_value_1 != src_reg_value_2)) {
                    miss_btfn += 1;
                }
            }

            if (src_reg_value_1 != src_reg_value_2) {
                taken_count += 1;
                miss_nt += 1;

                int bht_index = static_cast<int>(i) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == false) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = true;
                }

                int bht_2_value = bht_2_bit[bht_index];

                if (bht_2_value < 2) {
                    miss_2_bit += 1;
                }

                if (bht_2_value < 3) {
                    bht_2_bit[bht_index] += 1;
                }

                auto it = symbol_map.find(label);
                if (it != symbol_map.end()) {
                    if (static_cast<int>(i) <= it->second) {
                        miss_btfn += 1;
                    }
                    i = it->second;
                }
            } else {
                int bht_index = static_cast<int>(i) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == true) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = false;
                }

                int bht_2_value = bht_2_bit[bht_index];

                if (bht_2_value >= 2) {
                    miss_2_bit += 1;
                }

                if (bht_2_bit[bht_index] > 0) {
                    bht_2_bit[bht_index] -= 1;
                }
            }
        }

        // bge has rs1, rs2, L
        else if (instruction_set[i][0] == "BGE") {
            std::string rs1 = instruction_set[i][1];
            std::string rs2 = instruction_set[i][2];
            std::string label = instruction_set[i][3];

            remove_character(rs1, 'R');
            remove_character(rs2, 'R');

            int src_reg_1 = std::stoi(rs1);
            int src_reg_2 = std::stoi(rs2);

            int src_reg_value_1 = registers[src_reg_1].get_register_value();
            int src_reg_value_2 = registers[src_reg_2].get_register_value();

            branch_count += 1;

            auto it = symbol_map.find(label);
            if (it != symbol_map.end()) {
                if ((static_cast<int>(i) >= it->second) && !(src_reg_value_1 >= src_reg_value_2)) {
                    miss_btfn += 1;
                }
            }

            if (src_reg_value_1 >= src_reg_value_2) {
                taken_count += 1;
                miss_nt += 1;

                int bht_index = static_cast<int>(i) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == false) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = true;
                }

                int bht_2_value = bht_2_bit[bht_index];

                if (bht_2_value < 2) {
                    miss_2_bit += 1;
                }

                if (bht_2_value < 3) {
                    bht_2_bit[bht_index] += 1;
                }
                
                auto it = symbol_map.find(label);
                if (it != symbol_map.end()) {
                    if (static_cast<int>(i) <= it->second) {
                        miss_btfn += 1;
                    }
                    i = it->second;
                }
            } else {
                int bht_index = static_cast<int>(i) % 16;
                bool pred_taken = bht_1_bit[bht_index];

                if (pred_taken == true) {
                    miss_1_bit += 1;
                    bht_1_bit[bht_index] = false;
                }

                int bht_2_value = bht_2_bit[bht_index];

                if (bht_2_value >= 2) {
                    miss_2_bit += 1;
                }

                if (bht_2_bit[bht_index] > 0) {
                    bht_2_bit[bht_index] -= 1;
                }
            }
        }

        // stops execution
        else if (instruction_set[i][0] == "HALT") {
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