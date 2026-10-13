#ifndef REGISTER_H
#define REGISTER_H
#include <ostream>

class Register {
    private:
    // used to hold a register value (32 bit signed integer)
    int register_value;

    // used to hold register index and increments on each object construct
    int register_index;
    inline static int counter = 0;

    public:
    // register constructor
    Register();

    // getter and setters for register value
    int get_register_value();
    void set_register_value(int register_value);

    // getter for register index
    int get_register_index();

    friend std::ostream& operator<<(std::ostream& os, const Register& obj);
};

#endif