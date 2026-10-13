#include "../include/utils.h"
#include <string>
#include <iostream>

void remove_character(std::string &word, char character_to_search) {

    // finds index where R is
    std::size_t found = word.find_first_of(character_to_search);

    // if index != npos (nonexistent position)
    if (found != std::string::npos) {
        // erase 1 character starting at index found    
        word.erase(found,1);
    }
}