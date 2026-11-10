#ifndef PIPELINE_H
#define PIPELINE_H
#include <cstddef>

class Pipeline {

    public:
    
        struct PipelineRegister {
            std::size_t pc{};
            int rs1{};
            int rs2{};
            int dst{};
            int imm{};
        };

        PipelineRegister IF, ID, EX, MEM, WB;
        Pipeline();

    private:
};

#endif