#ifndef EXAMPLES_H
#define EXAMPLES_H

#include <string>
#include <vector>

struct Example {
    std::string id;       // research CSV
    std::string name;     // name for menu
    std::string formula;
    double lower, upper, exact;
};

std::vector<Example> getExamples();

#endif
