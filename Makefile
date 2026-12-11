CXX = g++
CFLAGS = -Wall -g -std=c++20 -o

TARGET_DIR = ./build

SRC_DIR = ./src
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/register.cpp $(SRC_DIR)/parser.cpp $(SRC_DIR)/utils.cpp $(SRC_DIR)/memory.cpp $(SRC_DIR)/assembler.cpp $(SRC_DIR)/instruction.cpp $(SRC_DIR)/pipeline.cpp 

INPUT = input.asm

# For HW_4:
TARGET_4 = hw4_toy_machine
CHECK_4 = hw4_check.sh

program_4:
	$(CXX) $(CFLAGS) $(TARGET_DIR)/$(TARGET_4) $(SOURCES)

run_4:
	cd $(TARGET_DIR) && ./$(TARGET_4) $(INPUT)

check_4:
	cd $(TARGET_DIR) && ./$(CHECK_4) ./$(TARGET_4)

