CXX = g++
CFLAGS = -Wall -g -std=c++20 -o

TARGET_DIR = ./build

SRC_DIR = ./src
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/register.cpp $(SRC_DIR)/parser.cpp $(SRC_DIR)/utils.cpp $(SRC_DIR)/memory.cpp $(SRC_DIR)/assembler.cpp $(SRC_DIR)/instruction.cpp $(SRC_DIR)/pipeline.cpp $(SRC_DIR)/cache.cpp 

INPUT = input.asm

# For HW_5:
TARGET_5 = hw5_toy_machine
CHECK_5 = hw5_check.sh

program_5:
	$(CXX) $(CFLAGS) $(TARGET_DIR)/$(TARGET_5) $(SOURCES)

run_5:
	cd $(TARGET_DIR) && ./$(TARGET_5) $(INPUT)

check_5:
	cd $(TARGET_DIR) && ./$(CHECK_5) ./$(TARGET_5)

