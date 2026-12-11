# risc-isa

# how to run

cd src  
g++ -Wall -g -std=c++20 -o ./build/hw4_toy_machine main.cpp register.cpp parser.cpp execution.cpp utils.cpp memory.cpp assembler.cpp instruction.cpp pipeline.cpp  
cd ../build  
./hw4_toy_machine input.asm

# how to run (using wsl)

wsl  
make  
make run_4

# labels

I resolved the labels with an initial pass reading the entire file which I then use to create a symbol table which stores the label and the line it begins at.  
Each branch and jump gets its target from the symbol table when the instructions are built.

# how the pipeline works

Each cycle I go through the stages in this order: WB then MEM then EX then ID and then I move everything forward and fetch the next instruction.  
WB goes first so the register file is already written before EX or ID read from it (same as the first half write and second half read in the handout).

# where do instructions pick up their operands

Branches (BEQ BNE BLT BGE) read their registers in ID in pipeline_execution.  
Every other instruction reads its registers in EX in ex_stage (this includes the data register of a store).  
Both use read_operand to pick the value. read_operand checks the instruction in MEM and if it is LOAD_I ADD SUB or MOVE and its rd matches the register it returns MEM.result (that is the EX/MEM path).  
If not it reads the register file which already has what WB wrote this cycle (that is the MEM/WB path).  
MEM is checked first since it is younger than WB so it wins if both write the same register.  
Loads are never forwarded from MEM because the stall check makes sure nothing needing a load value gets that far.

# where do I detect the hazards

Both are detected in ID in id_must_stall.  
Load use hazard: if the instruction in ID is not a branch and a load is in EX that writes one of its source registers then it stalls 1 cycle.  
Branch operand hazard: if the instruction in ID is a branch and the instruction in EX writes one of its registers it stalls. It also stalls if a load is in MEM writing one of them.  
When a stall happens ID and IF stay where they are and a bubble goes into EX and data_stall_count goes up by 1. The check happens again next cycle.

# how the 2 bit counters steer fetch

Read: in fetch when a conditional branch is fetched I look at bht_2_bit[pc % 16]. If it is 2 or 3 I save predicted_taken and set pc to the target. If not pc is just pc + 1.  
Update: in ID in the branch's last cycle (after any stalls) update_branch_stats runs and moves the counter up or down and updates all the miss counts.  
Then the real result is compared with predicted_taken. If they match nothing happens. If they dont match the instruction in IF is squashed and the correct pc is fetched next cycle (target if taken and pc + 1 if not) and ctrl_stall_count goes up by 1.  
JUMP is never predicted. It squashes IF in its ID cycle and fetches its target and adds 1 to ctrl stalls and 1 to jumps.