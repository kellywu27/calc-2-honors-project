// define the 7 solvable test integrals

#include "Examples.h"
#include <cmath>

std::vector<Example> getExamples() {
    const double pi = std::acos(-1.0);
    return {
        {"quadratic",   "Quadratic",        "x^2",         0, 1, 1.0 / 3},
        {"sine",        "Sine",             "sin(x)",      0, pi, 2},
        {"exponential", "Exponential",      "exp(x)",      0, 1, std::exp(1.0) - 1},
        {"rational",    "Rational",         "1/(1+x^2)",   0, 1, pi / 4},
        {"root",        "Square root",      "sqrt(x)",     0, 1, 2.0 / 3},
        {"modulus",      "Absolute value",   "abs(x-0.3)",  0, 1, 0.29},
        {"oscillatory", "Oscillating sine", "sin(9x)",     0, pi, 2.0 / 9}
    };
}
