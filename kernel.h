#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <complex>
#include <stdexcept>

// For C++11 compliance, we use boost::variant. If you were using C++17+, you could use std::variant.
#include <boost/variant.hpp>

// Forward declarations for types that will be fully defined later
class Matrix;
class Vector;

// --- Fundamental Data Types ---

// Using standard library types for simplicity. These could be replaced with arbitrary-precision libraries later.
using Integer = long long;
using Rational = double; // A proper Rational class would store numerator/denominator
using Complex = std::complex<double>;

// Special values
enum class Special { NaN, Inf };

// MathType: A variant that can hold any of our supported data types.
// We will add more types to this variant as we define them.
using MathType = boost::variant<
    Integer,
    Rational,
    Complex,
    Special,
    boost::recursive_wrapper<Matrix>, // For recursive variant definition
    boost::recursive_wrapper<Vector>
>;

// Environment: A dictionary for storing settings.
using Env = std::unordered_map<std::string, MathType>;

// --- Kernel Class ---
class Kernel {
public:
    Kernel();

    // Evaluates an expression (placeholder for now)
    MathType evaluate(const std::string& expression);

    // Store a result in the 'Ans' history
    void storeResult(const MathType& result);

    // Get a result from history
    MathType getAns(int index) const;

    // Manages variables
    void setVariable(const std::string& name, const MathType& value);
    MathType getVariable(const std::string& name) const;

    Env& getEnvironment();

private:
    std::vector<MathType> ansHistory; // Stores output in Ans[0], Ans[1]...
    std::unordered_map<std::string, MathType> symbolTable; // Stores user-defined variables
    Env environment; // Stores settings like precision, verbose, etc.

    void initializeEnvironment();
};

// --- Helper for printing our MathType variant ---
// We use a visitor to handle the different types
class PrintVisitor : public boost::static_visitor<> {
public:
    void operator()(Integer i) const;
    void operator()(Rational r) const;
    void operator()(Complex c) const;
    void operator()(Special s) const;
    void operator()(const Matrix& m) const; // Implementation will be in advanced_types.cpp
    void operator()(const Vector& v) const; // Implementation will be in advanced_types.cpp
};