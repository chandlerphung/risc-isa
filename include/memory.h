#ifndef MEMORY_H
#define MEMORY_H

#include <vector>
#include <cstdint>

class Memory {

    private:
        inline static std::vector<uint8_t> memory_vector = std::vector<uint8_t>(1024, 0);

    public:
        void store_word(int src_reg_value, int mem_offset);
        int load_word(int mem_offset);
        void store_byte(int src_reg_value, int mem_offset);
        int load_byte(int mem_offset);
};

#endif