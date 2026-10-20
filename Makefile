CXX = g++
CFLAGS = -Wall -g -std=c++20 -o

TARGET_DIR = ./build

SRC_DIR = ./src
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/register.cpp $(SRC_DIR)/parser.cpp $(SRC_DIR)/execution.cpp $(SRC_DIR)/utils.cpp $(SRC_DIR)/memory.cpp $(SRC_DIR)/assembler.cpp 

INPUT = input.asm

# For HW_2:
TARGET_2 = hw2_toy_machine
CHECK_2 = hw2_check.sh

program_2:
	$(CXX) $(CFLAGS) $(TARGET_DIR)/$(TARGET_2) $(SOURCES)

run_2:
	cd $(TARGET_DIR) && ./$(TARGET_2) $(INPUT)

check_2:
	cd $(TARGET_DIR) && ./$(CHECK_2) ./$(TARGET_2)

