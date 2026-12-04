#ifndef EXPRESSION_H
#define EXPRESSION_H

#include <cstddef>
#include <string>
#include <vector>

// turns expression into steps 4 evaluation
// e.g. "2x + sin(x)" can be evaluated @ diff values of x
class Expression {
public:
    explicit Expression(std::string formula);

    double evaluate(double x, std::vector<double>& workspace) const;
    std::size_t stepCount() const;
    bool usesVariable() const;

private:
    enum class Operation {
        Number, Variable, Add, Subtract, Multiply, Divide, Power,
        Negate, Sin, Cos, Tan, Exp, Log, Sqrt, Abs
    };
    struct Step {
        Operation operation;
        double number;
    };

    std::string formula_;
    std::size_t position_ = 0;
    std::vector<Step> steps_;
    bool usesVariable_ = false;

    void skipSpaces();
    bool match(char character);
    bool startsFactor();
    void addStep(Operation operation, double number = 0);
    void parseExpression();
    void parseTerm();
    void parseUnary();
    void parsePower();
    void parseValue();
};

#endif
