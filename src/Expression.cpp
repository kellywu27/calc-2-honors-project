// read & evaluate typed math

#include "Expression.h"

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <utility>

Expression::Expression(std::string formula) : formula_(std::move(formula)) {
    if (formula_.empty() || formula_.size() > 250)
        throw std::invalid_argument("Enter an expression:");

    for (char& character : formula_)
        character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));

    parseExpression();
    skipSpaces();
    if (position_ != formula_.size())
        throw std::invalid_argument("Unexpected text at character " +
                                    std::to_string(position_ + 1) + ".");
}

std::size_t Expression::stepCount() const { return steps_.size(); }
bool Expression::usesVariable() const { return usesVariable_; }

void Expression::skipSpaces() {
    while (position_ < formula_.size() &&
           std::isspace(static_cast<unsigned char>(formula_[position_])))
        ++position_;
}

bool Expression::match(char character) {
    skipSpaces();
    if (position_ < formula_.size() && formula_[position_] == character) {
        ++position_;
        return true;
    }
    return false;
}

bool Expression::startsFactor() {
    skipSpaces();
    if (position_ == formula_.size()) return false;
    unsigned char character = static_cast<unsigned char>(formula_[position_]);
    return std::isalnum(character) || character == '.' || character == '(';
}

void Expression::addStep(Operation operation, double number) {
    steps_.push_back({operation, number});
}

// order gives + - lowest prio and ^ highest
// recursion handles parentheses and right-associative powers: 2^3^2
void Expression::parseExpression() {
    parseTerm();
    while (true) {
        if (match('+')) { parseTerm(); addStep(Operation::Add); }
        else if (match('-')) { parseTerm(); addStep(Operation::Subtract); }
        else return;
    }
}

void Expression::parseTerm() {
    parseUnary();
    while (true) {
        if (match('*')) { parseUnary(); addStep(Operation::Multiply); }
        else if (match('/')) { parseUnary(); addStep(Operation::Divide); }
        else if (startsFactor()) { // allow 2x or 3(x+1).
            parseUnary();
            addStep(Operation::Multiply);
        } else return;
    }
}

void Expression::parseUnary() {
    if (match('+')) parseUnary();
    else if (match('-')) { parseUnary(); addStep(Operation::Negate); }
    else parsePower();
}

void Expression::parsePower() {
    parseValue();
    if (match('^')) { parseUnary(); addStep(Operation::Power); }
}

void Expression::parseValue() {
    if (match('(')) {
        parseExpression();
        if (!match(')')) throw std::invalid_argument("Missing closing parenthesis ')'");
        return;
    }

    skipSpaces();
    if (position_ == formula_.size())
        throw std::invalid_argument("The expression is incomplete!");

    unsigned char current = static_cast<unsigned char>(formula_[position_]);
    if (std::isdigit(current) || current == '.') {
        char* end = nullptr;
        double value = std::strtod(formula_.c_str() + position_, &end);
        if (end == formula_.c_str() + position_ || !std::isfinite(value))
            throw std::invalid_argument("Invalid number!");
        position_ = static_cast<std::size_t>(end - formula_.c_str());
        addStep(Operation::Number, value);
        return;
    }
    if (!std::isalpha(current))
        throw std::invalid_argument("Unexpected character at position " +
                                    std::to_string(position_ + 1) + ".");

    std::size_t start = position_;
    while (position_ < formula_.size() &&
           std::isalpha(static_cast<unsigned char>(formula_[position_])))
        ++position_;
    std::string name = formula_.substr(start, position_ - start);

    if (name == "x") { usesVariable_ = true; addStep(Operation::Variable); return; }
    if (name == "pi") { addStep(Operation::Number, std::acos(-1.0)); return; }
    if (name == "e") { addStep(Operation::Number, std::exp(1.0)); return; }

    if (!match('('))
        throw std::invalid_argument("Use function(arg), e.g. sin(x); unknown name: " + name);
    parseExpression();
    if (!match(')')) throw std::invalid_argument("Missing ')' after " + name + ".");

    if      (name == "sin")  addStep(Operation::Sin);
    else if (name == "cos")  addStep(Operation::Cos);
    else if (name == "tan")  addStep(Operation::Tan);
    else if (name == "exp")  addStep(Operation::Exp);
    else if (name == "log" || name == "ln") addStep(Operation::Log);
    else if (name == "sqrt") addStep(Operation::Sqrt);
    else if (name == "abs")  addStep(Operation::Abs);
    else throw std::invalid_argument("Unknown function: " + name + ".");
}

// workspace is reused instead of allocating memory @ every sample pt
double Expression::evaluate(double x, std::vector<double>& workspace) const {
    if (!std::isfinite(x)) throw std::domain_error("x must be finite.");
    if (workspace.size() < steps_.size()) workspace.resize(steps_.size());

    std::size_t top = 0;
    for (const Step& step : steps_) {
        if (step.operation == Operation::Number) {
            workspace[top++] = step.number;
            continue;
        }
        if (step.operation == Operation::Variable) {
            workspace[top++] = x;
            continue;
        }

        if (step.operation == Operation::Add || step.operation == Operation::Subtract ||
            step.operation == Operation::Multiply || step.operation == Operation::Divide ||
            step.operation == Operation::Power) {
            double right = workspace[--top];
            double& left = workspace[top - 1];
            switch (step.operation) {
                case Operation::Add:      left += right; break;
                case Operation::Subtract: left -= right; break;
                case Operation::Multiply: left *= right; break;
                case Operation::Divide:   left /= right; break;
                case Operation::Power:    left = std::pow(left, right); break;
                default: break;
            }
        } else {
            double& value = workspace[top - 1];
            switch (step.operation) {
                case Operation::Negate: value = -value; break;
                case Operation::Sin:    value = std::sin(value); break;
                case Operation::Cos:    value = std::cos(value); break;
                case Operation::Tan:    value = std::tan(value); break;
                case Operation::Exp:    value = std::exp(value); break;
                case Operation::Log:    value = std::log(value); break;
                case Operation::Sqrt:   value = std::sqrt(value); break;
                case Operation::Abs:    value = std::abs(value); break;
                default: break;
            }
        }
        if (!std::isfinite(workspace[top - 1]))
            throw std::domain_error("Function is undefined or overflows near x = " +
                                    std::to_string(x) + ".");
    }
    return workspace[0];
}
