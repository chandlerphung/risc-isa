#include "../include/parser.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>

std::vector<std::vector<std::string>> parse_instruction(char* input_file) {

    std::vector<std::vector<std::string>> instruction_vector;
    std::ifstream file(input_file);

    // error handling for reading file
    if (!file.is_open()) {
        std::cerr << "Error opening file : " << input_file << "\n";
        return instruction_vector;
    }

    std::string line;

    while (std::getline(file, line)) {
        
        // skips any empty lines, comment lines (even indented ones), and windows invisible characters
        std::size_t first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos || line[first] == '#') {
            continue;
        }

        std::vector<std::string> instructions;
        std::stringstream ss(line);
        std::string word;

        // extracts each word by space character and places into string vector
        while (ss >> word) {
            instructions.push_back(word);
        }

        // store instruction vector into vector which holds all instruction vectors
        instruction_vector.push_back(instructions);
    }
    return instruction_vector;
}
