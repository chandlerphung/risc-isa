#include "../include/assembler.h"
#include <map>
#include <vector>
#include <cstddef>

// used to create symbol table which stores a label as a key and the index of that label to start
std::map<std::string, std::size_t> create_symbol_table(std::vector<std::vector<std::string>>& instruction_set) {

    std::map<std::string, std::size_t> symbol_table;
    std::size_t index = 0;

    for (const auto& line : instruction_set) {
        std::size_t colon = line[0].find(':');
        if (colon != std::string::npos) {
            symbol_table.insert_or_assign(line[0].substr(0, colon), index);
        } else {
            index++;
        }
    }
    return symbol_table;
}