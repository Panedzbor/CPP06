#include "ScalarConverter.hpp"
#include <iostream>
#include <cstdlib>
#include <limits>
#include <cerrno>
#include <iomanip>

LiteralType validateChar(int i)
{
    if (!(i >= 20 && i <= 126))
        return INVALID;
    if ((i >= 48 && i <= 57))
        return INT;
    return CHAR;
}

LiteralType validateLiteral(const std::string& literal)
{
    struct Tokens {
        std::string number;
        bool dotIndicated;
        std::string fraction;
        bool float_specifier;
    };

    Tokens tokens = {"", 0, "", 0};
    
    if (literal.size() == 1)
        return validateChar(literal[0]);
    else if (literal == "-inf" || literal == "+inf" || literal == "nan")
        return DOUBLE;
    else if (literal == "-inff" || literal == "+inff" || literal == "nanf")
        return FLOAT;
    
    for (size_t i = 0; i < literal.size(); ++i)
    {
        if (!i && literal[i] == '-')
            continue;
        if (!tokens.dotIndicated && literal[i] == '.')
        {
            tokens.dotIndicated = true;
            continue;
        }
        if (!tokens.dotIndicated)
        {
            tokens.number.push_back(literal[i]);
            continue;
        }
        if (literal[i] == 'f' && !tokens.float_specifier)
        {
            tokens.float_specifier = true;
            continue;
        }
        if (!tokens.float_specifier)
        {
            tokens.fraction.push_back(literal[i]);
            continue;
        }
        return INVALID;
    }

    if ((tokens.number.find_first_not_of("0123456789") != std::string::npos || tokens.number.empty()) || 
        (!tokens.fraction.empty() && tokens.fraction.find_first_not_of("0123456789") != std::string::npos) ||
        (tokens.fraction.empty() && tokens.dotIndicated))
        return INVALID;

    if (tokens.float_specifier)
        return FLOAT;
    else if (tokens.dotIndicated)
        return DOUBLE;
    return INT;
}

void printScalarChar(int i)
{
    char ch;
    if (validateChar(i) != INVALID)
    {
        ch = static_cast<char>(i);
        std::cout << "char: '" << ch << "'\n";
    }
    else if (i >= 0 && i <= 127)
        std::cout << "char: Non displayable\n";
    else
        std::cout << "char: impossible\n";
}

void ScalarConverter::convert(const std::string& literal)
{
    Scalars scalars = {0, 0, 0, 0};
    LiteralType type = validateLiteral(literal);
    std::cout << std::fixed << std::setprecision(1);

    switch (type)
    {
        case CHAR:
        {
            scalars.c = literal[0];
            scalars.i = static_cast<int>(scalars.c);
            scalars.d = static_cast<double>(scalars.c);
            scalars.f = static_cast<float>(scalars.c);

            std::cout << "char: '" << scalars.c << "'\n";
            std::cout << "int: " << scalars.i << "\n";
            std::cout << "float: " << scalars.f << "f\n";
            std::cout << "double: " << scalars.d << "\n";
    
            return;
        }
        case INT:
        {
            char* end;
            long n = std::strtol(literal.c_str(), &end, 10);
            if (errno == ERANGE || n > std::numeric_limits<int>::max() || n < std::numeric_limits<int>::min())
                break;
            
            scalars.i = static_cast<int>(n);
            scalars.d = static_cast<double>(scalars.i);
            scalars.f = static_cast<float>(scalars.i);
            
            printScalarChar(scalars.i);
            std::cout << "int: " << scalars.i << "\n";
            std::cout << "float: " << scalars.f << "f\n";
            std::cout << "double: " << scalars.d << "\n";
            
            return;
        }
        case FLOAT:
        {
            char* end;
            double d = std::strtod(literal.c_str(), &end);
            if (errno == ERANGE)
                break;
            else if (d != d || d == std::numeric_limits<double>::infinity() || d == -std::numeric_limits<double>::infinity())
            {/* skip */}
            else if (d > std::numeric_limits<float>::max() || d < -std::numeric_limits<float>::max())
                break;

            scalars.f = static_cast<float>(d);
            scalars.d = static_cast<double>(scalars.f);
            
            if (scalars.f != scalars.f || scalars.f == std::numeric_limits<float>::infinity() || scalars.f == -std::numeric_limits<float>::infinity() ||
                scalars.f > std::numeric_limits<int>::max() || scalars.f < std::numeric_limits<int>::min())
            {
                std::cout << "char: impossible\n";
                std::cout << "int: impossible\n";
            }
            else
            {
                scalars.i = static_cast<int>(scalars.f);
                printScalarChar(scalars.i);
                std::cout << "int: " << scalars.i << "\n";
            }
            
            std::cout << "float: " << scalars.f << "f\n";
            std::cout << "double: " << scalars.d << "\n";
            
            return;
        }
        case DOUBLE:
        {
            char* end;
            double d = std::strtod(literal.c_str(), &end);
            if (errno == ERANGE)
                break;

            scalars.d = d;
            if (scalars.d != scalars.d || scalars.d == std::numeric_limits<double>::infinity() || scalars.d == -std::numeric_limits<double>::infinity())
            {
                scalars.f = static_cast<float>(scalars.d);
                std::cout << "char: impossible\n";
                std::cout << "int: impossible\n";
                std::cout << "float: " << scalars.f << "f\n";
                std::cout << "double: " << scalars.d << "\n";
                return;
            }
            if (scalars.d > std::numeric_limits<float>::max() || scalars.d < -std::numeric_limits<float>::max())
            {
                std::cout << "char: impossible\n";
                std::cout << "int: impossible\n";
                std::cout << "float: impossible\n";
                std::cout << "double: " << scalars.d << "\n";
                return;
            }
            if (scalars.d > std::numeric_limits<int>::max() || scalars.d < std::numeric_limits<int>::min())
            {
                scalars.f = static_cast<float>(scalars.d);
                std::cout << "char: impossible\n";
                std::cout << "int: impossible\n";
                std::cout << "float: " << scalars.f << "f\n";
                std::cout << "double: " << scalars.d << "\n";
                return;
            }

            scalars.i = static_cast<int>(scalars.d);
            scalars.f = static_cast<float>(scalars.d);
            
            printScalarChar(scalars.i);
            std::cout << "int: " << scalars.i << "\n";
            std::cout << "float: " << scalars.f << "f\n";
            std::cout << "double: " << scalars.d << "\n";

            return;
        }
        case INVALID:
            break;
    }
    std::cout << "Invalid literal\n";
}



// non displayable chars
// overflow
// no sense conversion

/*
we get the input, convert it to string and pass to convert()

vaidate the type
    
tokenizer
[sign][number][dot][fraction][float specifier]
[char]
[sign][string][float specifier]

if len str == 1 -> check char -> hande char
else if str[0] == "-" -> sign active, else sign = ""
if str[0 or 1] is number -> number active -> iterate until dot or end
    if dot found -> check number + iterate until float specifier or end
        if float specifier found -> check drob and after specifier -> handle float
        else check drob -> handle double
    else -> check number
else -> check if str is inf / inff / nan / nanf -> handle float / double

char - check for displayable char -> static cast
int - check overflow, check printability -> static cast
float - check overflow, check printability -> static cast
double - check overflow, check printability -> static cast
*/