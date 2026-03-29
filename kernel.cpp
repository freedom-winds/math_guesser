#include "kernel.h"
#include "types.h"
#include <iostream>

Kernel::Kernel() {
    initializeEnvironment();
}

void Kernel::initializeEnvironment() {
    // Set up default environment variables
    environment["precision"] = static_cast<Integer>(6);
    environment["verbose"] = static_cast<Integer>(1);
}

MathType Kernel::evaluate(const std::string& expression) {
    // This is a placeholder. The actual evaluation logic will connect
    // the tokenizer, parser, and kernel. For now, it returns a dummy value.
    std::cout << "Kernel evaluating: " << expression << std::endl;
    return static_cast<Integer>(42); // Dummy result
}

void Kernel::storeResult(const MathType& result) {
    ansHistory.insert(ansHistory.begin(), result);
}

MathType Kernel::getAns(int index) const {
    if (index >= 0 && index < ansHistory.size()) {
        return ansHistory[index];
    }
    throw std::out_of_range("Invalid index for Ans.");
}

void Kernel::setVariable(const std::string& name, const MathType& value) {
    symbolTable[name] = value;
}

MathType Kernel::getVariable(const std::string& name) const {
    if (symbolTable.count(name)) {
        return symbolTable.at(name);
    }
    // A more advanced version would check for built-in constants like 'pi' here
    throw std::runtime_error("Variable not found: " + name);
}

Env& Kernel::getEnvironment() {
    return environment;
}

// --- PrintVisitor Implementation ---
void PrintVisitor::operator()(Integer i) const {
    std::cout << i;
}

void PrintVisitor::operator()(Rational r) const {
    std::cout << r;
}

void PrintVisitor::operator()(Complex c) const {
    std::cout << "(" << c.real() << ", " << c.imag() << "i)";
}

void PrintVisitor::operator()(Special s) const {
    switch (s) {
    case Special::NaN:
        std::cout << "NaN";
        break;
    case Special::Inf:
        std::cout << "inf";
        break;
    }
}