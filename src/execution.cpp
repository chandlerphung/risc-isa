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

            if (src_reg_value_1 == src_reg_value_2) {
                auto it = symbol_map.find(label);
                if (it != symbol_map.end()) {
                    i = it->second;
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

            if (src_reg_value_1 < src_reg_value_2) {
                auto it = symbol_map.find(label);
                if (it != symbol_map.end()) {
                    i = it->second;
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

            if (src_reg_value_1 != src_reg_value_2) {
                auto it = symbol_map.find(label);
                if (it != symbol_map.end()) {
                    i = it->second;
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

            if (src_reg_value_1 >= src_reg_value_2) {
                auto it = symbol_map.find(label);
                if (it != symbol_map.end()) {
                    i = it->second;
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
}