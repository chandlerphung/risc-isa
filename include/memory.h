#ifndef MEMORY_H
#define MEMORY_H

#include <vector>
#include <cstdint>

class Memory {

    private:
        inline static std::vector<uint8_t> memory_vector = std::vector<uint8_t>(1024, 0);

    public:
        void store_word(int src_reg_value, int imm_value, int base_register_value);
        int load_word(int imm_value, int base_register_value);
        void store_byte(int src_reg_value, int imm_value, int base_register_value);
        int load_byte(int imm_value, int base_register_value);
};

#endif