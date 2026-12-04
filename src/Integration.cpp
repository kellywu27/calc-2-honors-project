// compute the 5 numerical integration approxs.

#include "Integration.h"

#include <cmath>
#include <stdexcept>
#include <vector>

Result integrate(const Expression& function, double lower, double upper, int n) {
    if (!std::isfinite(lower) || !std::isfinite(upper) || lower >= upper)
        throw std::invalid_argument("Bounds must be finite, with lower < upper");
    if (n < 2 || n > 1000000 || n % 2 != 0)
        throw std::invalid_argument("Subdivisions must be even (2 to 1,000,000)");

    double width = (upper - lower) / n;
    if (!std::isfinite(width) || width <= 0)
        throw std::invalid_argument("This interval is too large or too small :(");

    std::vector<double> workspace(function.stepCount());
    double first = function.evaluate(lower, workspace);
    double last  = function.evaluate(upper, workspace);

    // long double sums reduce rounding error for large subdivision counts
    long double inside = 0, midpoint = 0, simpsonInside = 0;
    for (int i = 0; i < n; ++i) {
        midpoint += function.evaluate(lower + (i + 0.5) * width, workspace);
        if (i > 0) {
            double y = function.evaluate(lower + i * width, workspace);
            inside += y;
            simpsonInside += (i % 2 == 0 ? 2.0L : 4.0L) * y;
        }
    }

    long double h = width;
    Estimates values = {
        static_cast<double>(h * (first + inside)),
        static_cast<double>(h * (inside + last)),
        static_cast<double>(h * midpoint),
        static_cast<double>(h * (0.5L * (first + last) + inside)),
        static_cast<double>((h / 3) * (first + last + simpsonInside))
    };

    for (double estimate : values)
        if (!std::isfinite(estimate))
            throw std::overflow_error("A numerical approximation overflowed :(");

    return {n, values};
}
