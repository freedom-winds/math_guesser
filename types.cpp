#include "types.h"

void PrintVisitor::operator()(const Matrix& m) const {
    std::cout << m.mat << std::endl;
}

void PrintVisitor::operator()(const Vector& v) const {
    std::cout << v.vec.transpose() << std::endl; // Print as a row for readability
}