#pragma once

#include "A.hpp"
#include "B.hpp"
#include "C.hpp"

enum Class {
    Class_A = 0,
    Class_B,
    Class_C
};

Base* generate(void);
void identify(Base* p);
void identify(Base& p);