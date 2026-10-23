#include <cstdint>
#include <iostream>

#include "../include/memory.h"

// stores a word in little endian into memory
void Memory::store_word(int src_reg_value, int imm_value, int base_register_value) {

    int count = 0;

    for (int i = imm_value+base_register_value; i < imm_value+base_register_value+4; i++) {
        uint8_t byte = src_reg_value >> count * 8;
        count += 1;
        memory_vector.at(i) = byte;
    }
}

// loads a word read in little endian from memory
int Memory::load_word(int imm_value, int base_register_value) {

    uint8_t byte_0 = memory_vector.at(imm_value+base_register_value);
    uint8_t byte_1 = memory_vector.at(imm_value+base_register_value+1);
    uint8_t byte_2 = memory_vector.at(imm_value+base_register_value+2);
    uint8_t byte_3 = memory_vector.at(imm_value+base_register_value+3);
    
    int word = (byte_3 << 24) | (byte_2 << 16) | (byte_1 << 8) | byte_0;
    return word;
}

// stores a single byte in memory
void Memory::store_byte(int src_reg_value, int imm_value, int base_register_value) {
    uint8_t byte = src_reg_value;
    memory_vector.at(imm_value+base_register_value) = byte;
}

// loads a single byte from memory
int Memory::load_byte(int imm_value, int base_register_value) {
    int byte = memory_vector.at(imm_value+base_register_value);
    return byte;
}