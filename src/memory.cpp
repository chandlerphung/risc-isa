#include <cstdint>
#include <iostream>

#include "../include/memory.h"

void Memory::store_word(int src_reg_value, int imm_value, int base_register_value) {

    int count = 0;

    for (int i = imm_value+base_register_value; i < imm_value+base_register_value+4; i++) {
        uint8_t byte = src_reg_value >> count * 8;
        count += 1;
        memory_vector.at(i) = byte;
    }
}

int Memory::load_word(int imm_value, int base_register_value) {

    uint8_t byte_0 = memory_vector.at(imm_value+base_register_value);
    uint8_t byte_1 = memory_vector.at(imm_value+base_register_value+1);
    uint8_t byte_2 = memory_vector.at(imm_value+base_register_value+2);
    uint8_t byte_3 = memory_vector.at(imm_value+base_register_value+3);
    
    int word = (byte_3 << 24) | (byte_2 << 16) | (byte_1 << 8) | byte_0;
    return word;
}

void Memory::store_byte(int src_reg_value, int imm_value, int base_register_value) {
    uint8_t byte = src_reg_value;
    memory_vector.at(imm_value+base_register_value) = byte;
}

int Memory::load_byte(int imm_value, int base_register_value) {
    int byte = memory_vector.at(imm_value+base_register_value);
    return byte;
}