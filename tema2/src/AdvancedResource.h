#ifndef ADVANCEDRESOURCE_H
#define ADVANCEDRESOURCE_H

#include "Resource.h"

// Derived class demonstrating Item 12
// Must copy ALL parts including base class parts
class AdvancedResource : public Resource {
public:
    // Constructor
    AdvancedResource(const char* name = "Unnamed", int priority = 0, double* data = nullptr, int size = 0);
    
    // Copy constructor (Item 12 - must invoke base class copy constructor)
    AdvancedResource(const AdvancedResource& other);
    
    // Assignment operator (Items 10, 11, 12)
    // Item 10: Returns reference to *this
    // Item 11: Handles self-assignment
    // Item 12: Must copy base class parts too
    AdvancedResource& operator=(const AdvancedResource& rhs);
    
    // Destructor
    ~AdvancedResource() override;
    
    // Display override
    void display() const override;
    
private:
    int priority;          // Additional data member in derived class
    double* data;          // Another dynamically allocated resource
    int dataSize;          // Size of data array
    
    void logOperation(const char* operation) const;
};

#endif // ADVANCEDRESOURCE_H

