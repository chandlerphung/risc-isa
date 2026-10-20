#include "../include/utils.h"
#include <string>
#include <iostream>
#include <cstddef>

void remove_character(std::string &word, char character_to_search) {

    // finds index where R is
    std::size_t found = word.find_first_of(character_to_search);

    // if index != npos (nonexistent position)
    if (found != std::string::npos) {
        // erase 1 character starting at index found    
        word.erase(found,1);
    }
}

int get_number_after_character(std::string& input, char character_before_number) {

    // finds the start position of that character and returns the first integer stopping at non numeric
    size_t start_pos = input.find(character_before_number);

    return std::stoi(input.substr(start_pos+1));
}