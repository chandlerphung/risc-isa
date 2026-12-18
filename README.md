# RISC CPU Simulator

A C++ simulator for a custom 14-instruction RISC ISA, built for my Computer Architecture course (UAB). It includes an assembler, a 5-stage pipeline, branch predictors, and a data cache.

## Features
- **Assembler:** reads assembly text with labels and `#` comments, and resolves branch targets
- **5-stage pipeline:** IF, ID, EX, MEM, WB with data forwarding, load-use stall detection, and squashing on branch mispredicts
- **Branch prediction:** static not-taken, backward-taken/forward-not-taken, 1-bit, and 2-bit (16-entry history table), with misprediction counts for each
- **Data cache:** 2-way set-associative, 16-byte blocks, LRU, write-back, write-allocate. Misses are classified as compulsory, capacity, or conflict
- **Stats:** cycles, instructions, data and control stalls, branch and cache statistics

## Instruction set
8 registers (R0-R7).

| Type | Instructions |
|---|---|
| Arithmetic | `LOAD_I`, `ADD`, `SUB`, `MOVE` |
| Memory | `LOAD`, `STORE`, `LOAD_B`, `STORE_B` |
| Control | `JUMP`, `BEQ`, `BNE`, `BLT`, `BGE`, `HALT` |

## Build and run
```
[your build commands, e.g. cmake -B build && cmake --build build]
./[executable] program.asm
```

## Example
```
LOAD_I R0 5
LOAD_I R1 0
LOAD_I R2 1
loop:
ADD R1 R1 R0
SUB R0 R0 R2
BNE R0 R3 loop
HALT
```
Sums 5+4+3+2+1 into R1. The program prints the final register values, then the branch, cycle, stall, and cache statistics. [Paste your real output here.]

## Tech
C++20