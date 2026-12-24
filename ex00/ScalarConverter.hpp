#pragma once

#include <string>

struct Scalars {
    char    c;
    int     i;
    float   f;
    double  d;
};

enum LiteralType {
    CHAR,
    INT,
    FLOAT,
    DOUBLE,
    INVALID
};

class ScalarConverter {
    public:
        static void convert(const std::string& literal);
    
    private:
        ScalarConverter();
        ScalarConverter(const ScalarConverter& source);
        ScalarConverter& operator=(const ScalarConverter& source);
        ~ScalarConverter();
};