// print tables, report errors, & export CSV files

#include "Results.h"
#include "Examples.h"

#include <array>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {
const std::array<std::string, 5> METHOD_NAMES = {
    "L RIEMANN", "R RIEMANN", "MIDPOINT", "TRAPEZOID", "SIMPSON"
};

void printHeader() {
    std::cout << std::left << std::setw(8) << "n";
    for (const std::string& name : METHOD_NAMES)
        std::cout << std::right << std::setw(14) << name;
    std::cout << "\n" << std::string(78, '-') << "\n";
}
}

void displayResults(const std::vector<Result>& results,
                    double exact, bool hasExact) {
    std::cout << "\n - APPROXIMATIONS - \n";
    printHeader();
    std::cout << std::scientific << std::setprecision(6);
    for (const Result& result : results) {
        std::cout << std::left << std::setw(8) << result.subdivisions;
        for (double value : result.values)
            std::cout << std::right << std::setw(14) << value;
        std::cout << '\n';
    }

    if (hasExact) {
        std::cout << "\nExact answer: " << exact << "\n\n - ABSOLUTE ERRORS - (smaller = better) \n";
        printHeader();
        for (const Result& result : results) {
            std::cout << std::left << std::setw(8) << result.subdivisions;
            for (double value : result.values)
                std::cout << std::right << std::setw(14) << std::abs(value - exact);
            std::cout << '\n';
        }

        const Result& last = results.back();
        int best = 0;
        for (int i = 1; i < 5; ++i)
            if (std::abs(last.values[i] - exact) < std::abs(last.values[best] - exact))
                best = i;
        std::cout << "\nClosest at n = " << last.subdivisions << ": "
                  << METHOD_NAMES[best] << " (absolute error = "
                  << std::abs(last.values[best] - exact) << ")\n";
    } else {
        std::cout << "\n(OPTIONAL): Enter an exact answer to compare absolute errors.\n";
    }
    std::cout << std::defaultfloat << '\n';
}

void saveResultsCSV(const std::string& filename, const std::vector<Result>& results,
                    double exact, bool hasExact) {
    std::ofstream file(filename);
    if (!file) throw std::runtime_error("Could not create the CSV file.");
    file << "n,left,right,midpoint,trapezoid,simpson";
    if (hasExact)
        file << ",exact,error_left,error_right,error_midpoint,error_trapezoid,error_simpson";
    file << '\n' << std::setprecision(17);
    for (const Result& result : results) {
        file << result.subdivisions;
        for (double value : result.values) file << ',' << value;
        if (hasExact) {
            file << ',' << exact;
            for (double value : result.values) file << ',' << std::abs(value - exact);
        }
        file << '\n';
    }
    if (!file) throw std::runtime_error("Saving the CSV file failed.");
}

// keeps same CSV column order as the research report's prior data
// this mode runs w/o interactive prompts: ./numerical_integration --batch
void printBatchCSV() {
    const std::vector<Example> examples = getExamples();
    std::cout << "test,n,exact,left,right,midpoint,trapezoid,simpson,"
              << "error_left,error_right,error_midpoint,error_trapezoid,error_simpson,"
              << "calls_left,calls_right,calls_midpoint,calls_trapezoid,calls_simpson\n"
              << std::setprecision(17);
    for (const Example& example : examples) {
        Expression function(example.formula);
        for (int n : {4, 8, 16, 32, 64, 128, 256, 512, 1024}) {
            Result result = integrate(function, example.lower, example.upper, n);
            std::cout << example.id << ',' << n << ',' << example.exact;
            for (double value : result.values) std::cout << ',' << value;
            for (double value : result.values)
                std::cout << ',' << std::abs(value - example.exact);
            // function calls required when each method is computed alone
            // computing all methods together requires 2*n+1 evaluations
            std::cout << ',' << n << ',' << n << ',' << n << ',' << n+1
                      << ',' << n+1 << '\n';
        }
    }
}
