#include "../include/assembler.h"

// builds the symbol table: label name -> index of the next real instruction
// label lines don't count as instructions so only non-label lines bump the index
std::map<std::string, std::size_t> create_symbol_table(std::vector<std::vector<std::string>>& instruction_set) {

    std::map<std::string, std::size_t> symbol_table;
    std::size_t index = 0;

    for (const auto& line : instruction_set) {
        std::size_t colon = line[0].find(':');
        if (colon != std::string::npos) {
            symbol_table[line[0].substr(0, colon)] = index;
        } else {
            index++;
        }
    }
    return symbol_table;
}