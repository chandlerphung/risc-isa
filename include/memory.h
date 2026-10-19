#ifndef MEMORY_H
#define MEMORY_H

#include <vector>
#include <cstdint>

class Memory {

    public:
        inline static std::vector<uint8_t> memory_vector = std::vector<uint8_t>(1024, 0);

};

#endif