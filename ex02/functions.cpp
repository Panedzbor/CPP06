#include "functions.hpp"
#include <ctime>
#include <iostream>

Base* generate(void)
{
    Base * ptr;
    int choice = std::time(NULL) % 3;

    switch (choice)
    {
        case Class_A:
        {
            ptr = new A();
            std::cout << "A* ptr generated\n";
            break;
        }
        case Class_B:
        {
            ptr = new B();
            std::cout << "B* ptr generated\n";
            break;
        }
        case Class_C:
        {
            ptr = new C();
            std::cout << "C* ptr generated\n";
            break;
        }
    }

    return ptr;
}

void identify(Base* p)
{
    if (dynamic_cast<A*>(p))
        std::cout << "Pointer belongs to class A\n";
    else if (dynamic_cast<B*>(p))
        std::cout << "Pointer belongs to class B\n";
    else if (dynamic_cast<C*>(p))
        std::cout << "Pointer belongs to class C\n";
}

void identify(Base& p)
{
    try
    {
        (void)dynamic_cast<A&>(p);
        std::cout << "Reference belongs to class A\n";
    }
    catch(...)
    {}

    try
    {
        (void)dynamic_cast<B&>(p);
        std::cout << "Reference belongs to class B\n";
    }
    catch(...)
    {}

    try
    {
        (void)dynamic_cast<C&>(p);
        std::cout << "Reference belongs to class C\n";
    }
    catch(...)
    {}

}
