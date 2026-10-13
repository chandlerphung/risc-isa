#include "../include/execution.h"
#include <iostream>
#include <string>
#include <vector>
#include "../include/register.h"

void execute_instructions(std::vector<Register> &registers, std::vector<std::vector<std::string>> instruction_set) {

    // instruction set format
    // ["LOAD_I", "R0", 30]

    for (size_t i = 0; i < instruction_set.size(); i++) {
    
        // load_i has rd and imm
        if (instruction_set[i][0] == "LOAD_I") {

            std::string rd = instruction_set[i][1];
            std::string imm = instruction_set[i][2];
            
            // finds index where R is
            std::size_t found = rd.find_first_of('R');

            // if index != npos (nonexistent position)
            if (found != std::string::npos) {
                // erase 1 character starting at index found
                rd.erase(found,1);
            }

            int dst_reg = std::stoi(rd);
            int imm_value = std::stoi(imm);

            registers[dst_reg].set_register_value(imm_value);
        }

        // add has rd, rs1, rs2
        else if (instruction_set[i][0] == "ADD") {

            std::string rd = instruction_set[i][1];
            std::string rs1 = instruction_set[i][2];
            std::string rs2 = instruction_set[i][3];

            std::size_t found_1 = rd.find_first_of('R');

            // if index != npos (nonexistent position)
            if (found_1 != std::string::npos) {
                // erase 1 character starting at index found
                rd.erase(found_1,1);
            }

            std::size_t found_2 = rs1.find_first_of('R');

            // if index != npos (nonexistent position)
            if (found_2 != std::string::npos) {
                // erase 1 character starting at index found
                rs1.erase(found_2,1);
            }

            std::size_t found_3 = rs2.find_first_of('R');

            // if index != npos (nonexistent position)
            if (found_3 != std::string::npos) {
                // erase 1 character starting at index found
                rs2.erase(found_3,1);
            }

            int dst_reg = std::stoi(rd);
            int src_reg_1 = std::stoi(rs1);
            int src_reg_2 = std::stoi(rs2);

            int src_reg_1_value = registers[src_reg_1].get_register_value();
            int src_reg_2_value = registers[src_reg_2].get_register_value();

            registers[dst_reg].set_register_value(src_reg_1_value + src_reg_2_value);
        }

        // stops execution
        else if (instruction_set[i][0] == "HALT") {
            break;
        }

    }

}