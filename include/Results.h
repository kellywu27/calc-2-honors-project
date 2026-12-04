// print tables, report errors, & export CSV files

#ifndef RESULTS_H
#define RESULTS_H

#include "Integration.h"
#include <string>
#include <vector>

void displayResults(const std::vector<Result>& results,
                    double exact, bool hasExact);
void saveResultsCSV(const std::string& filename, const std::vector<Result>& results,
                    double exact, bool hasExact);
void printBatchCSV();

#endif
