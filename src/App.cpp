// handle menu, prompts, invalid input, & user choice

#include "App.h"
#include "Examples.h"
#include "Expression.h"
#include "Integration.h"
#include "Results.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct InputClosed {}; 

std::string ask(const std::string& prompt) {
    std::cout << prompt << std::flush;
    std::string answer;
    if (!std::getline(std::cin, answer)) throw InputClosed{};
    std::size_t first = answer.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    std::size_t last = answer.find_last_not_of(" \t\r\n");
    return answer.substr(first, last - first + 1);
}

// bounds & known exact values may include consts (e.g. pi/2)
double evaluateConstant(const std::string& text) {
    Expression expression(text);
    if (expression.usesVariable())
        throw std::invalid_argument("Use a constant here, not x.");
    std::vector<double> workspace(expression.stepCount());
    return expression.evaluate(0, workspace);
}

double askConstant(const std::string& prompt) {
    while (true) {
        try { return evaluateConstant(ask(prompt)); }
        catch (const std::exception& error) {
            std::cout << "  Please try again: " << error.what() << "\n";
        }
    }
}

int askSubdivisions() {
    while (true) {
        std::string answer = ask("Subdivision count [n] (must be even, default = 8): ");
        if (answer.empty()) return 8;
        try {
            std::size_t end = 0;
            int n = std::stoi(answer, &end);
            if (end == answer.size() && n >= 2 && n <= 1000000 && n % 2 == 0)
                return n;
        } catch (const std::exception&) {}
        std::cout << "  Enter an EVEN whole number (2 to 1,000,000)\n";
    }
}

void showHelp() {
    std::cout << "\n - HOW TO ENTER A FUNCTION - \n"
              << "  Variable:     x\n"
              << "  Constants:    pi, e\n"
              << "  Operators:    +  -  *  /  ^  ( )\n"
              << "  Functions:    sin, cos, tan, exp, log, ln, sqrt, abs\n\n"
              << "  Examples:     x^2, 2x+3, sin(x), sqrt(x), 1/(1+x^2)\n"
              << "  Bounds:       Numbers or expressions (e.g. pi/2)\n"
              << "\n"
              << "The program calculates 5 approximation methods at\n"
              << "n, 2n, 4n, and 8n (up to 1,000,000 subdivisions)\n\n"
              << "Provide exact values to find absolute error.\n"
              << "\n"
              << "NOTES: Function must be finite at sampled points.\n"
              << "Numerical sampling cannot detect all discontinuities!\n"
              << "Smaller absolute error = more accurate!\n";

}

void runCalculation(const std::string& formula, double lower, double upper,
                    double exact, bool hasExact) {
    Expression function(formula);
    if (lower >= upper)
        throw std::invalid_argument("Upper bound must be greater than lower bound.");
    int n = askSubdivisions();

    std::vector<Result> results;
    for (int factor : {1, 2, 4, 8}) {
        if (n > 1000000 / factor) break;
        results.push_back(integrate(function, lower, upper, n * factor));
    }

    std::cout << "\nFunction: f(x) = " << formula << "\n"
              << "Interval: [" << std::setprecision(10) << lower << ", " << upper << "]\n";
    displayResults(results, exact, hasExact);

    std::string save = ask("Save these results to CSV? (Y/N): ");
    if (save == "y" || save == "Y" || save == "yes" || save == "YES") {
        std::string filename = ask("File name [results.csv]: ");
        if (filename.empty()) filename = "results.csv";
        saveResultsCSV(filename, results, exact, hasExact);
        std::cout << "Saved: " << filename << "\n";
    }
}

void chooseExample() {
    const std::vector<Example> examples = getExamples();
    std::cout << "\n - PROVIDED EXAMPLES - \n";
    for (std::size_t i = 0; i < examples.size(); ++i)
        std::cout << "  " << i + 1 << ") " << examples[i].name
                  << "  -  " << examples[i].formula << '\n';
    while (true) {
        std::string answer = ask("Select (1-7) [0 to return]: ");
        if (answer == "0" || answer.empty()) return;
        try {
            std::size_t end = 0;
            int number = std::stoi(answer, &end);
            if (end == answer.size() && number >= 1 &&
                number <= static_cast<int>(examples.size())) {
                const Example& example = examples[number - 1];
                runCalculation(example.formula, example.lower, example.upper,
                               example.exact, true);
                return;
            }
        } catch (const std::exception&) {}
        std::cout << "  Please choose 1-" << examples.size() << " or 0.\n";
    }
}

void chooseCustom() {
    std::cout << "\n - CUSTOM FUNCTION -\n"
              << "(e.g. x^2, sin(x), exp(-x^2), or 2x+3)\n";
    std::string formula;
    while (true) {
        formula = ask("Enter f(x) [B to go back]: ");
        if (formula == "b" || formula == "B" || formula == "back") return;
        try {
            Expression check(formula);
            break;
        } catch (const std::exception& error) {
            std::cout << "  " << error.what() << " Try again.\n";
        }
    }

    double lower = askConstant("Lower bound (a): ");
    double upper;
    do {
        upper = askConstant("Upper bound (b): ");
        if (upper <= lower) std::cout << "  b must be greater than a!\n";
    } while (upper <= lower);

    bool hasExact = false;
    double exact = 0;
    while (true) {
        std::string answer = ask("\nExact integral (OPTIONAL; ENTER to skip): ");
        if (answer.empty()) break;
        try {
            exact = evaluateConstant(answer);
            hasExact = true;
            break;
        } catch (const std::exception& error) {
            std::cout << "  " << error.what() << " Try again.\n";
        }
    }
    runCalculation(formula, lower, upper, exact, hasExact);
}

} // namespace

void runInteractive() {
    std::cout << "\n====================================\n"
              << "       NUMERICAL INTEGRATION\n"
              << "====================================\n";
    try {
        while (true) {
            std::cout << "\n-+- MAIN MENU -+-\n"
                      << "  1) Examples\n"
                      << "  2) Enter function\n"
                      << "  3) Help\n"
                      << "  0) Exit\n";
            std::string choice = ask("Select (0-3): ");
            if (choice == "0" || choice == "q" || choice == "Q") break;
            if (choice == "3") { showHelp(); continue; }
            if (choice != "1" && choice != "2") {
                std::cout << "Enter: 0, 1, 2, or 3\n";
                continue;
            }
            try {
                if (choice == "1") chooseExample();
                else chooseCustom();
            } catch (const std::exception& error) {
                std::cout << "\nCould not calculate: " << error.what()
                          << "\nReturning to the main menu.\n";
            }
        }
    } catch (const InputClosed&) {
    }
    std::cout << "\nGoodbye!\n";
}