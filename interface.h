#pragma once
#include "kernel.h"
#include "tokenizer.h"

class Interface {
public:
    Interface();
    void run(); // Main shell loop

private:
    Kernel kernel;
    Tokenizer tokenizer;
};