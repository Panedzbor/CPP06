#include "Serializer.hpp"
#include <iostream>

int main(void)
{
    Data data = {"", 0};
    Data* result;

    result = Serializer::deserialize(Serializer::serialize(&data));

    std::cout << "Original ptr: " << &data << "\nRegained ptr: " << result << "\n";
    std::string match = &data == result ? "Match" : "Differ";
    std::cout << "Result: " << match << "\n";

    return 0;
}