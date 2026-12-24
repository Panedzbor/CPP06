#pragma once

#include <string>
#include <stdint.h>

struct Data {
    std::string str;
    int num;
};

class Serializer {
    public:
        static uintptr_t serialize(Data* ptr);
        static Data* deserialize(uintptr_t raw);
    
    private:
        Serializer();
        Serializer(const Serializer& source);
        Serializer& operator=(const Serializer& source);
        ~Serializer();
};