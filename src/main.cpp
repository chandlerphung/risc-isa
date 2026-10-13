#include <iostream>
#include <vector>
#include <string>
#include "../include/register.h"
#include "../include/parser.h"

int main(int argc, char* argv[]) {

    std::vector<std::vector<std::string>> instruction_set_vector;

    instruction_set_vector = parse_instruction(argv[1]);

    return 0;
}