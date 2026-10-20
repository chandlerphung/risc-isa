CXX = g++
CFLAGS = -Wall -g -std=c++20 -o

TARGET_DIR = ./build

SRC_DIR = ./src
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/register.cpp $(SRC_DIR)/parser.cpp $(SRC_DIR)/execution.cpp $(SRC_DIR)/utils.cpp $(SRC_DIR)/memory.cpp

INPUT = input.asm

# For HW_1:
TARGET_1 = hw1_toy_machine
CHECK_1 = hw1_check.sh

program_1:
	$(CXX) $(CFLAGS) $(TARGET_DIR)/$(TARGET_1) $(SOURCES)

run_1:
	cd $(TARGET_DIR) && ./$(TARGET_1) $(INPUT)

check_1:
	cd $(TARGET_DIR) && ./$(CHECK_1) ./$(TARGET_1)

