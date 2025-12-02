#include <iostream>
#include <string>
#include <limits>

// Forward declarations
namespace Item13 {
    void runAllExamples();
}

namespace Item14 {
    void runAllExamples();
}

void printHeader() {
    std::cout << "\n";
    std::cout << "╔══════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                                                              ║\n";
    std::cout << "║          EFFECTIVE C++: RESOURCE MANAGEMENT                  ║\n";
    std::cout << "║                                                              ║\n";
    std::cout << "║  Item 13: Use objects to manage resources (RAII)            ║\n";
    std::cout << "║  Item 14: Think carefully about copying behavior            ║\n";
    std::cout << "║                                                              ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════╝\n";
}

void printMenu() {
    std::cout << "\n";
    std::cout << "╔══════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                         MAIN MENU                            ║\n";
    std::cout << "╠══════════════════════════════════════════════════════════════╣\n";
    std::cout << "║  1. Item 13: RAII Demonstration                              ║\n";
    std::cout << "║  2. Item 14: Copying Behavior Demonstration                  ║\n";
    std::cout << "║  3. Run All Examples                                         ║\n";
    std::cout << "║  0. Exit                                                     ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════╝\n";
    std::cout << "\nEnter your choice: ";
}

int main() {
    printHeader();
    
    while (true) {
        printMenu();
        
        int choice;
        std::cin >> choice;
        
        // Clear input buffer
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1:
                Item13::runAllExamples();
                std::cout << "\n[Press Enter to continue...]";
                std::cin.get();
                break;
                
            case 2:
                Item14::runAllExamples();
                std::cout << "\n[Press Enter to continue...]";
                std::cin.get();
                break;
                
            case 3:
                Item13::runAllExamples();
                std::cout << "\n\n";
                Item14::runAllExamples();
                std::cout << "\n[Press Enter to continue...]";
                std::cin.get();
                break;
                
            case 0:
                std::cout << "\n╔══════════════════════════════════════════════════════════════╗\n";
                std::cout << "║  Thank you for exploring RAII and resource management!      ║\n";
                std::cout << "║  Remember: Always use smart pointers and RAII principles!   ║\n";
                std::cout << "╚══════════════════════════════════════════════════════════════╝\n\n";
                return 0;
                
            default:
                std::cout << "\n[ERROR] Invalid choice. Please try again.\n";
                std::cout << "[Press Enter to continue...]";
                std::cin.get();
                break;
        }
    }
    
    return 0;
}

