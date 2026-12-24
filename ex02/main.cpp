#include "functions.hpp"
#include <iostream>

int main(void)
{
    std::cout << "Generate a pointer\n";
    Base* ptr = generate();

    std::cout << "Identify the derived class\n";
    identify(ptr);

    std::cout << "Identify through reference\n";
    identify(*ptr);

    return 0;
}