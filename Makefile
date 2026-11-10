CXX = g++
CFLAGS = -Wall -g -std=c++20 -o

TARGET_DIR = ./build

SRC_DIR = ./src
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/register.cpp $(SRC_DIR)/parser.cpp $(SRC_DIR)/execution.cpp $(SRC_DIR)/utils.cpp $(SRC_DIR)/memory.cpp $(SRC_DIR)/assembler.cpp $(SRC_DIR)/instruction.cpp $(SRC_DIR)/pipeline.cpp 

INPUT = input.asm

# For HW_3:
TARGET_3 = hw3_toy_machine
CHECK_3 = hw3_check.sh

program_3:
	$(CXX) $(CFLAGS) $(TARGET_DIR)/$(TARGET_3) $(SOURCES)

run_3:
	cd $(TARGET_DIR) && ./$(TARGET_3) $(INPUT)

check_3:
	cd $(TARGET_DIR) && ./$(CHECK_3) ./$(TARGET_3)

