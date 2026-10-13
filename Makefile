CXX = g++
CFLAGS = -Wall -g -std=c++20 -o

TARGET_DIR = ./build

SRC_DIR = ./src
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/register.cpp $(SRC_DIR)/parser.cpp $(SRC_DIR)/execution.cpp $(SRC_DIR)/utils.cpp

INPUT = input.asm

# For HW_0:
TARGET_0 = hw0_toy_machine
CHECK_0 = hw0_check.sh

program_0:
	$(CXX) $(CFLAGS) $(TARGET_DIR)/$(TARGET_0) $(SOURCES)

run_0:
	cd $(TARGET_DIR) && ./$(TARGET_0) $(INPUT)

check_0:
	cd $(TARGET_DIR) && ./$(CHECK_0) ./$(TARGET_0)

