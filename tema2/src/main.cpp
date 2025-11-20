#include "Resource.h"
#include "AdvancedResource.h"
#include <iostream>

void printSeparator(const char* title) {
    std::cout << "\n========== " << title << " ==========\n";
}

void testItem10() {
    printSeparator("ITEM 10: Assignment operators return reference to *this");
    std::cout << "This allows assignment chaining: a = b = c\n\n";
    
    Resource r1("Resource1");
    Resource r2("Resource2");
    Resource r3("Resource3");
    
    std::cout << "Before chained assignment:\n";
    r1.display();
    r2.display();
    r3.display();
    
    std::cout << "\nPerforming chained assignment: r1 = r2 = r3\n";
    r1 = r2 = r3;
    
    std::cout << "\nAfter chained assignment (all should be 'Resource3'):\n";
    r1.display();
    r2.display();
    r3.display();
}

void testItem11() {
    printSeparator("ITEM 11: Handle assignment to self in operator=");
    std::cout << "Self-assignment must be handled safely\n\n";
    
    Resource r1("SelfAssignTest");
    std::cout << "Original resource:\n";
    r1.display();
    
    std::cout << "\nPerforming self-assignment: r1 = r1\n";
    r1 = r1;
    
    std::cout << "\nAfter self-assignment (should be unchanged):\n";
    r1.display();
}

void testItem12() {
    printSeparator("ITEM 12: Copy all parts of an object (including base class)");
    std::cout << "Derived class copying functions must invoke base class copying functions\n\n";
    
    double data1[] = {1.1, 2.2, 3.3};
    double data2[] = {4.4, 5.5};
    
    AdvancedResource ar1("Advanced1", 10, data1, 3);
    AdvancedResource ar2("Advanced2", 20, data2, 2);
    
    std::cout << "Original objects:\n";
    ar1.display();
    ar2.display();
    
    std::cout << "\n--- Copy Constructor ---\n";
    AdvancedResource ar3(ar1);
    std::cout << "\nCopied object:\n";
    ar3.display();
    
    std::cout << "\n--- Copy Assignment ---\n";
    ar3 = ar2;
    std::cout << "\nAfter assignment:\n";
    ar3.display();
    
    std::cout << "\n--- Self-Assignment ---\n";
    ar3 = ar3;
    std::cout << "\nAfter self-assignment:\n";
    ar3.display();
}

int main() {
    std::cout << "╔════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║     TEMA 2: Effective C++ Items 10, 11, 12                    ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════════╝\n";
    
    try {
        testItem10();
        testItem11();
        testItem12();
        
        printSeparator("SUMMARY");
        std::cout << "✓ Item 10: Assignment operators return reference to *this\n";
        std::cout << "✓ Item 11: Handle assignment to self in operator=\n";
        std::cout << "✓ Item 12: Copy all parts of an object\n";
        std::cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
        std::cout << "║                    All tests completed!                        ║\n";
        std::cout << "╚════════════════════════════════════════════════════════════════╝\n";
        
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}

