#include "ScalarConverter.hpp"
#include <iostream>

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cout << "Usage: ./<exec_file> <scalar>\n";
        return 1;
    }

    std::string str(argv[1]);
    ScalarConverter::convert(str);
    
    return 0;
}