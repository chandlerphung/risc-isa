# risc-isa

# how to run

cd src  
g++ -Wall -g -std=c++20 -o ./build/hw2_toy_machine main.cpp register.cpp parser.cpp execution.cpp utils.cpp memory.cpp assembler.cpp  
cd ../build  
./hw2_toy_machine input.asm

# how to run (using wsl)

wsl  
make  
make run_2

#  

I resolved the labels with an inital pass reading the entire file which I the create a symbol table which is able to extract the label and the line it begins at.  
With the symbol table built, I can retrieve the value where to set the index during the execution of the instructions.  

With my execution loop, my predictor counts are within each of the branching opcodes (BEQ, BGE, etc.) and are implemented within the ifs branch is taken and the elses branch if it is not taken.