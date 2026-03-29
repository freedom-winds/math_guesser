#pragma once
#include <iostream>
// Make sure Eigen's path is in your include directories
#include <Eigen/Dense>
#include "kernel.h" // We need the PrintVisitor declaration

// --- Advanced Data Types ---
class Matrix {
public:
    Eigen::MatrixXd mat;
    Matrix(int rows, int cols) : mat(rows, cols) {}
};

class Vector {
public:
    Eigen::VectorXd vec;
    Vector(int size) : vec(size) {}
};

// We need to provide the implementation for the visitor here, where Matrix/Vector are fully defined.
void PrintVisitor::operator()(const Matrix& m) const;
void PrintVisitor::operator()(const Vector& v) const;