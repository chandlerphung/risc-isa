CXX = g++
CFLAGS = -Wall -g -std=c++20 -o

TARGET_DIR = ./build
TARGET = hw0_toy_machine
INPUT = input.asm

SRC_DIR = ./src
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/register.cpp $(SRC_DIR)/parser.cpp $(SRC_DIR)/execution.cpp $(SRC_DIR)/utils.cpp

program:
	$(CXX) $(CFLAGS) $(TARGET_DIR)/$(TARGET) $(SOURCES)

run:
	cd $(TARGET_DIR) && ./$(TARGET) $(INPUT)