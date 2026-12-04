#ifndef INTEGRATION_H
#define INTEGRATION_H

#include "Expression.h"
#include <array>

// order: L riemann, R riemann, midpoint, trapezoid, simpson
using Estimates = std::array<double, 5>;

struct Result {
    int subdivisions;
    Estimates values;
};

// simpson's requires even # of subdivisions
Result integrate(const Expression& function, double lower, double upper,
                 int subdivisions);

#endif
