#include "Investment.h"
#include <memory>
#include <iostream>
#include <stdexcept>

// ============================================================================
// ITEM 13: Use objects to manage resources
// ============================================================================

namespace Item13 {

// BAD EXAMPLE 1: Resource leak - forgot to delete
void badExample1_forgotDelete() {
    std::cout << "\n=== BAD EXAMPLE 1: Forgot to delete ===\n";
    Investment* pInv = createInvestment("stock");
    pInv->describe();
    // OOPS! Forgot to delete pInv - RESOURCE LEAK!
    std::cout << "Function ends without deleting - LEAK!\n";
}

// BAD EXAMPLE 2: Resource leak - early return
void badExample2_earlyReturn(bool condition) {
    std::cout << "\n=== BAD EXAMPLE 2: Early return ===\n";
    Investment* pInv = createInvestment("bond");
    pInv->describe();
    
    if (condition) {
        std::cout << "Early return - forgot to delete!\n";
        return; // RESOURCE LEAK!
    }
    
    delete pInv; // Never reached if early return
}

// BAD EXAMPLE 3: Resource leak - exception thrown
void riskyOperation() {
    throw std::runtime_error("Something went wrong!");
}

void badExample3_exception() {
    std::cout << "\n=== BAD EXAMPLE 3: Exception thrown ===\n";
    Investment* pInv = createInvestment("stock");
    pInv->describe();
    
    try {
        riskyOperation(); // Throws exception
        delete pInv; // Never reached!
    } catch (const std::exception& e) {
        std::cout << "Exception caught: " << e.what() << "\n";
        std::cout << "Forgot to delete in exception handler - LEAK!\n";
    }
}

// GOOD EXAMPLE 1: Using std::unique_ptr (modern replacement for auto_ptr)
void goodExample1_uniquePtr() {
    std::cout << "\n=== GOOD EXAMPLE 1: std::unique_ptr ===\n";
    std::unique_ptr<Investment> pInv(createInvestment("stock"));
    pInv->describe();
    std::cout << "Function ends - unique_ptr automatically deletes!\n";
    // No explicit delete needed - destructor handles it
}

// GOOD EXAMPLE 2: unique_ptr with early return
void goodExample2_uniquePtrEarlyReturn(bool condition) {
    std::cout << "\n=== GOOD EXAMPLE 2: unique_ptr with early return ===\n";
    std::unique_ptr<Investment> pInv(createInvestment("bond"));
    pInv->describe();
    
    if (condition) {
        std::cout << "Early return - but unique_ptr will still clean up!\n";
        return; // NO LEAK - destructor still called
    }
    
    std::cout << "Normal path\n";
}

// GOOD EXAMPLE 3: unique_ptr with exception
void goodExample3_uniquePtrException() {
    std::cout << "\n=== GOOD EXAMPLE 3: unique_ptr with exception ===\n";
    std::unique_ptr<Investment> pInv(createInvestment("stock"));
    pInv->describe();
    
    try {
        riskyOperation();
    } catch (const std::exception& e) {
        std::cout << "Exception caught: " << e.what() << "\n";
        std::cout << "But unique_ptr will still clean up during stack unwinding!\n";
    }
    // pInv automatically deleted here
}

// GOOD EXAMPLE 4: std::shared_ptr for shared ownership
void goodExample4_sharedPtr() {
    std::cout << "\n=== GOOD EXAMPLE 4: std::shared_ptr ===\n";
    
    std::shared_ptr<Investment> pInv1(createInvestment("bond"));
    std::cout << "pInv1 created, ref count: " << pInv1.use_count() << "\n";
    
    {
        std::shared_ptr<Investment> pInv2 = pInv1; // Share ownership
        std::cout << "pInv2 shares ownership, ref count: " << pInv1.use_count() << "\n";
        pInv2->describe();
        
        std::shared_ptr<Investment> pInv3 = pInv1; // Another share
        std::cout << "pInv3 shares ownership, ref count: " << pInv1.use_count() << "\n";
        
        std::cout << "Inner scope ends...\n";
    }
    
    std::cout << "After inner scope, ref count: " << pInv1.use_count() << "\n";
    std::cout << "Outer scope ends - last reference will delete the object\n";
}

// Demonstrating unique_ptr transfer of ownership
void goodExample5_ownershipTransfer() {
    std::cout << "\n=== GOOD EXAMPLE 5: Ownership transfer ===\n";
    
    std::unique_ptr<Investment> pInv1(createInvestment("stock"));
    std::cout << "pInv1 owns the resource: " << (pInv1 ? "YES" : "NO") << "\n";
    
    // Transfer ownership (like auto_ptr behavior)
    std::unique_ptr<Investment> pInv2 = std::move(pInv1);
    std::cout << "After move:\n";
    std::cout << "  pInv1 owns the resource: " << (pInv1 ? "YES" : "NO") << "\n";
    std::cout << "  pInv2 owns the resource: " << (pInv2 ? "YES" : "NO") << "\n";
    
    pInv2->describe();
    std::cout << "pInv2 will delete the resource when it goes out of scope\n";
}

void runAllExamples() {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════════╗\n";
    std::cout << "║           ITEM 13: USE OBJECTS TO MANAGE RESOURCES        ║\n";
    std::cout << "║                    (RAII Principle)                        ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════╝\n";
    
    // Demonstrate BAD examples (resource leaks)
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "DEMONSTRATING RESOURCE LEAKS (BAD PRACTICES)\n";
    std::cout << std::string(60, '=') << "\n";
    
    badExample1_forgotDelete();
    badExample2_earlyReturn(true);
    try {
        badExample3_exception();
    } catch (...) {}
    
    // Demonstrate GOOD examples (RAII)
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "DEMONSTRATING RAII (GOOD PRACTICES)\n";
    std::cout << std::string(60, '=') << "\n";
    
    goodExample1_uniquePtr();
    goodExample2_uniquePtrEarlyReturn(true);
    
    try {
        goodExample3_uniquePtrException();
    } catch (...) {}
    
    goodExample4_sharedPtr();
    goodExample5_ownershipTransfer();
    
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "KEY TAKEAWAYS:\n";
    std::cout << "1. Resources acquired in constructor, released in destructor\n";
    std::cout << "2. Use smart pointers (unique_ptr, shared_ptr) instead of raw pointers\n";
    std::cout << "3. RAII ensures proper cleanup even with exceptions or early returns\n";
    std::cout << "4. unique_ptr: exclusive ownership, move semantics\n";
    std::cout << "5. shared_ptr: shared ownership, reference counting\n";
    std::cout << std::string(60, '=') << "\n";
}

} // namespace Item13

