// check expressions, formulas, & error handling

#include "Tests.h"
#include "Expression.h"
#include "Integration.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

bool closeTo(double actual, double expected, double tolerance = 1e-10) {
    return std::abs(actual - expected) <= tolerance;
}

void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error("Test failed: " + message);
}

double evaluate(const std::string& formula, double x) {
    Expression expression(formula);
    std::vector<double> workspace(expression.stepCount());
    return expression.evaluate(x, workspace);
}

bool rejectsDomain(const std::string& formula, double lower, double upper, int n) {
    try { integrate(Expression(formula), lower, upper, n); }
    catch (const std::domain_error&) { return true; }
    return false;
}

bool rejectsInvalid(const std::string& formula, double lower, double upper, int n) {
    try { integrate(Expression(formula), lower, upper, n); }
    catch (const std::invalid_argument&) { return true; }
    return false;
}

} // namespace

void runTests() {
    // parser: operations, associativity, implicit multiplication, constants
    require(closeTo(evaluate("-x^2+2^3^2", 3), 503), "powers and unary minus");
    require(closeTo(evaluate("2x+3(x+1)", 2), 13), "implicit multiplication");
    require(closeTo(evaluate("sin(pi/2)+ln(e)", 0), 2), "functions and constants");
    require(closeTo(evaluate("2^-2 + .5", 0), 0.75), "negative exponent");
    require(closeTo(evaluate("exp(0)+cos(0)+abs(-1)", 0), 3), "additional functions");
    require(closeTo(evaluate("sqrt(9)+log(e^2)", 0), 5), "sqrt and logarithm");
    require(!Expression("pi/2").usesVariable(), "constant input detection");
    require(Expression("x^2").usesVariable(), "variable input detection");

    Result square = integrate(Expression("x^2"), 0, 1, 4);
    require(closeTo(square.values[0], 0.21875), "left Riemann sum");
    require(closeTo(square.values[1], 0.46875), "right Riemann sum");
    require(closeTo(square.values[2], 0.328125), "midpoint rule");
    require(closeTo(square.values[3], 0.34375), "trapezoidal rule");
    require(closeTo(square.values[4], 1.0 / 3), "Simpson's rule");

    Result line = integrate(Expression("2*x+1"), 0, 1, 10);
    require(closeTo(line.values[2], 2), "midpoint integrates linear exactly");
    require(closeTo(line.values[3], 2), "trapezoid integrates linear exactly");
    require(closeTo(line.values[4], 2), "Simpson integrates linear exactly");

    // both exact results matter: abs(x-0.2) -> 0.34, abs(x-0.3) -> 0.29
    // original report uses the second formula, preserve in Examples.cpp
    Result corner = integrate(Expression("abs(x-0.3)"), 0, 1, 10);
    require(closeTo(corner.values[2], 0.29), "original absolute-value example");
    require(closeTo(corner.values[3], 0.29), "trapezoid at the corner");
    Result anotherCorner = integrate(Expression("abs(x-0.2)"), 0, 1, 10);
    require(closeTo(anotherCorner.values[2], 0.34), "alternate corner exact value");

    Result narrow = integrate(Expression("sin(x)"), 0, std::acos(-1.0), 128);
    require(std::abs(narrow.values[4] - 2) < 1e-7, "sine integral accuracy");

    require(rejectsDomain("1/x", 0, 1, 8), "undefined endpoint");
    require(rejectsDomain("sqrt(x)", -1, 1, 8), "outside function domain");
    require(rejectsInvalid("x", 0, 1, 3), "odd Simpson n");
    require(rejectsInvalid("x", 2, 1, 8), "reversed interval");
    require(rejectsInvalid("x", 0, 1, 1000002), "too many subdivisions");

    bool rejected = false;
    try { Expression invalid("sin("); }
    catch (const std::invalid_argument&) { rejected = true; }
    require(rejected, "incomplete expression");
    rejected = false;
    try { Expression invalid("unknown(x)"); }
    catch (const std::invalid_argument&) { rejected = true; }
    require(rejected, "unknown function");

    std::cout << "All 27 checks passed.\n";
}
