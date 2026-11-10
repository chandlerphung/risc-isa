#include "../include/instruction.h"
#include <string>
#include <unordered_map>
#include <map>
#include "../include/utils.h"

OpCode string_to_opcode(const std::string& str) {

    static const std::unordered_map<std::string, OpCode> opcode_map = {
        {"LOAD_I", OpCode::LOAD_I}, 
        {"ADD", OpCode::ADD}, 
        {"SUB", OpCode::SUB}, 
        {"MOVE", OpCode::MOVE}, 
        {"STORE", OpCode::STORE}, 
        {"LOAD", OpCode::LOAD}, 
        {"STORE_B", OpCode::STORE_B}, 
        {"LOAD_B", OpCode::LOAD_B}, 
        {"JUMP", OpCode::JUMP}, 
        {"BEQ", OpCode::BEQ}, 
        {"BLT", OpCode::BLT}, 
        {"BNE", OpCode::BNE}, 
        {"BGE", OpCode::BGE}, 
        {"HALT", OpCode::HALT}, 
    };

    auto it = opcode_map.find(str);

    if (it != opcode_map.end()) {
        return it->second;
    }

    return OpCode::HALT;
}

std::vector<Instruction> instuction_lines_to_instructions(std::vector<std::vector<std::string>>& instruction_lines, std::map<std::string, std::size_t>& symbol_map) {

    std::vector<Instruction> instructions;

    for (std::size_t pc = 0; pc < instruction_lines.size(); pc++) {

        Instruction instruction;

        instruction.op_code = string_to_opcode(instruction_lines[pc][0]);
        instruction.pc = pc;

        switch (instruction.op_code) {

            case OpCode::LOAD_I: {
                std::string rd = instruction_lines[pc][1];
                std::string imm = instruction_lines[pc][2];
                remove_character(rd, 'R');

                int dst_reg = std::stoi(rd);
                int imm_value = std::stoi(imm);

                instruction.rd = dst_reg;
                instruction.imm = imm_value;
                instruction.is_valid = true;
                instructions.push_back(instruction);
                break;
            }
                
            case OpCode::ADD: {
                std::string rd = instruction_lines[pc][1];
                std::string rs1 = instruction_lines[pc][2];
                std::string rs2 = instruction_lines[pc][3];

                remove_character(rd, 'R');
                remove_character(rs1, 'R');
                remove_character(rs2, 'R');

                int dst_reg = std::stoi(rd);
                int src_reg_1 = std::stoi(rs1);
                int src_reg_2 = std::stoi(rs2);

                instruction.rd = dst_reg;
                instruction.rs1 = src_reg_1;
                instruction.rs2 = src_reg_2;
                instruction.is_valid = true;

                instructions.push_back(instruction);
                break;
            }
            
            case OpCode::SUB: {
                std::string rd = instruction_lines[pc][1];
                std::string rs1 = instruction_lines[pc][2];
                std::string rs2 = instruction_lines[pc][3];

                remove_character(rd, 'R');
                remove_character(rs1, 'R');
                remove_character(rs2, 'R');

                int dst_reg = std::stoi(rd);
                int src_reg_1 = std::stoi(rs1);
                int src_reg_2 = std::stoi(rs2);

                instruction.rd = dst_reg;
                instruction.rs1 = src_reg_1;
                instruction.rs2 = src_reg_2;
                instruction.is_valid = true;

                instructions.push_back(instruction);
                break;                
            }

            case OpCode::MOVE: {
                std::string rd = instruction_lines[pc][1];
                std::string rs = instruction_lines[pc][2];

                remove_character(rd, 'R');
                remove_character(rs, 'R');

                int dst_reg = std::stoi(rd);
                int src_reg = std::stoi(rs);

                instruction.rd = dst_reg;
                instruction.rs1 = src_reg;
                instruction.is_valid = true;

                instructions.push_back(instruction);
                break; 
            }

            case OpCode::STORE: {
                std::string rs = instruction_lines[pc][1];

                remove_character(rs, 'R');

                int src_reg = std::stoi(rs);
                int imm_value = std::stoi(instruction_lines[pc][2]);
                int base_register = get_number_after_character(instruction_lines[pc][2], 'R');

                instruction.rs1 = src_reg;
                instruction.imm = imm_value;
                instruction.rs2 = base_register;
                instruction.is_valid = true;

                instructions.push_back(instruction);
                break; 
            }

            case OpCode::LOAD: {
                std::string rd = instruction_lines[pc][1];

                remove_character(rd, 'R');

                int dst_reg = std::stoi(rd);
                int imm_value = std::stoi(instruction_lines[pc][2]);
                int base_register = get_number_after_character(instruction_lines[pc][2], 'R');

                instruction.rd = dst_reg;
                instruction.imm = imm_value;
                instruction.rs1 = base_register;
                instruction.is_valid = true;

                instructions.push_back(instruction);
                break; 
            }

            case OpCode::STORE_B: {
                std::string rs = instruction_lines[pc][1];

                remove_character(rs, 'R');

                int src_reg = std::stoi(rs);
                int imm_value = std::stoi(instruction_lines[pc][2]);
                int base_register = get_number_after_character(instruction_lines[pc][2], 'R');

                instruction.rs1 = src_reg;
                instruction.imm = imm_value;
                instruction.rs2 = base_register;
                instruction.is_valid = true;

                instructions.push_back(instruction);
                break; 
            }

            case OpCode::LOAD_B: {
                std::string rd = instruction_lines[pc][1];

                remove_character(rd, 'R');

                int dst_reg = std::stoi(rd);
                int imm_value = std::stoi(instruction_lines[pc][2]);
                int base_register = get_number_after_character(instruction_lines[pc][2], 'R');

                instruction.rd = dst_reg;
                instruction.imm = imm_value;
                instruction.rs1 = base_register;
                instruction.is_valid = true;

                instructions.push_back(instruction);
                break; 
            }

            case OpCode::JUMP: {
                std::string label = instruction_lines[pc][1];

                auto it = symbol_map.find(label);
                    if (it != symbol_map.end()) {
                        instruction.target = it->second;
                    }

                instruction.is_valid = true;
                instructions.push_back(instruction);
                break; 
            }

            case OpCode::BEQ: {
                std::string rs1 = instruction_lines[pc][1];
                std::string rs2 = instruction_lines[pc][2];
                std::string label = instruction_lines[pc][3];

                auto it = symbol_map.find(label);
                    if (it != symbol_map.end()) {
                        instruction.target = it->second;
                    }

                remove_character(rs1, 'R');
                remove_character(rs2, 'R');

                int src_reg_1 = std::stoi(rs1);
                int src_reg_2 = std::stoi(rs2);

                instruction.rs1 = src_reg_1;
                instruction.rs2 = src_reg_2;
                instruction.is_valid = true;

                instructions.push_back(instruction);
                break; 
            }

            case OpCode::BLT: {
                std::string rs1 = instruction_lines[pc][1];
                std::string rs2 = instruction_lines[pc][2];
                std::string label = instruction_lines[pc][3];

                auto it = symbol_map.find(label);
                    if (it != symbol_map.end()) {
                        instruction.target = it->second;
                    }

                remove_character(rs1, 'R');
                remove_character(rs2, 'R');

                int src_reg_1 = std::stoi(rs1);
                int src_reg_2 = std::stoi(rs2);

                instruction.rs1 = src_reg_1;
                instruction.rs2 = src_reg_2;
                instruction.is_valid = true;

                instructions.push_back(instruction);
                break; 
            }

            case OpCode::BNE: {
                std::string rs1 = instruction_lines[pc][1];
                std::string rs2 = instruction_lines[pc][2];
                std::string label = instruction_lines[pc][3];

                auto it = symbol_map.find(label);
                    if (it != symbol_map.end()) {
                        instruction.target = it->second;
                    }

                remove_character(rs1, 'R');
                remove_character(rs2, 'R');

                int src_reg_1 = std::stoi(rs1);
                int src_reg_2 = std::stoi(rs2);

                instruction.rs1 = src_reg_1;
                instruction.rs2 = src_reg_2;
                instruction.is_valid = true;

                instructions.push_back(instruction);
                break; 
            }

            case OpCode::BGE: {
                std::string rs1 = instruction_lines[pc][1];
                std::string rs2 = instruction_lines[pc][2];
                std::string label = instruction_lines[pc][3];

                auto it = symbol_map.find(label);
                    if (it != symbol_map.end()) {
                        instruction.target = it->second;
                    }

                remove_character(rs1, 'R');
                remove_character(rs2, 'R');

                int src_reg_1 = std::stoi(rs1);
                int src_reg_2 = std::stoi(rs2);

                instruction.rs1 = src_reg_1;
                instruction.rs2 = src_reg_2;
                instruction.is_valid = true;

                instructions.push_back(instruction);
                break; 
            }

            case OpCode::HALT: {
                instruction.is_valid = true;
                instructions.push_back(instruction);
                break;
            }
            
            default: {
                instructions.push_back(instruction);
                break;
            }
        }
    }
    return instructions;
}