#include "validation.hpp"
#include <iostream>
#include <stdexcept>
#include <string>

template <typename F>
bool rejects(F action) {
    try {
        action();
        return false;
    } catch (const std::invalid_argument&) {
        return true;
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) return 2;

    int test = std::stoi(argv[1]);
    bool passed = false;

    switch (test) {
        case 1:
            validation::validateId("1001");
            passed = true;
            break;
        case 2:
            passed = rejects([] { validation::validateId("abc"); });
            break;
        case 3:
            passed = rejects([] { validation::validateId(""); });
            break;
        case 4:
            passed = rejects([] {
                validation::validateId(std::string(21, '1'));
            });
            break;
        case 5:
            validation::validateEmail("student@example.com");
            passed = true;
            break;
        case 6:
            passed = rejects([] {
                validation::validateEmail("invalid-email");
            });
            break;
        case 7:
            passed = rejects([] {
                validation::validateField("", "Name", 100);
            });
            break;
        case 8:
            passed = rejects([] {
                validation::validateField("   ", "Name", 100);
            });
            break;
        case 9:
            passed = rejects([] {
                validation::validateField(std::string(101, 'A'), "Name", 100);
            });
            break;
        case 10:
            passed = rejects([] {
                validation::validateField("Ali\nTest", "Name", 100);
            });
            break;
        default:
            return 2;
    }

    if (!passed) {
        std::cerr << "Test " << test << " FAILED\n";
        return 1;
    }

    std::cout << "Test " << test << " PASSED\n";
    return 0;
}
