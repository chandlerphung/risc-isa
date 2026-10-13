#include "../include/register.h"
#include <ostream>

Register::Register() {
    // all register values start at 0
    this->register_value = 0; 
    this->register_index = this->counter++;
}

int Register::get_register_value() {
    return this->register_value;
}

void Register::set_register_value(int register_value) {
    this->register_value = register_value;
}

int Register::get_register_index() {
    return this->register_index;
}

std::ostream& operator<<(std::ostream& os, const Register& obj) {
    os << "R" << obj.register_index << "=" << obj.register_value;
    return os;
}