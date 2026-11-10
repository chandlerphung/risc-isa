#include "../include/assembler.h"
#include <map>
#include <vector>
#include <cstddef>

// used to create symbol table which stores a label as a key and the index of that label to start
std::map<std::string, std::size_t> create_symbol_table(std::vector<std::vector<std::string>>& instruction_set) {

    std::map<std::string, std::size_t> symbol_table;

    for (std::size_t i = 0; i < instruction_set.size(); i++) {
        if (instruction_set[i][0].find(':') != instruction_set[i][0].npos) {

            std::string label = instruction_set[i][0].substr(0, instruction_set[i][0].find(':'));
            symbol_table.insert_or_assign(label, i);
        }
    }
    return symbol_table;
}