// launch menu / tests

#include "App.h"
#include "Tests.h"
#include "Results.h"

#include <exception>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    try {
        if (argc == 1) runInteractive();
        else if (argc == 2 && std::string(argv[1]) == "--batch") printBatchCSV();
        else if (argc == 2 && (std::string(argv[1]) == "--test" ||
                               std::string(argv[1]) == "--self-test")) runTests();
        else {
            std::cerr << "Usage: " << argv[0] << " [--test | --batch]\n";
            return 2;
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
