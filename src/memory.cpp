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