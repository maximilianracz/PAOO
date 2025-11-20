#ifndef RESOURCE_H
#define RESOURCE_H

#include <iostream>
#include <cstring>
#include <ctime>

// Base class demonstrating Items 10, 11, 12
class Resource {
public:
    // Constructor
    Resource(const char* name = "Unnamed");
    
    // Copy constructor (Item 12 - copy all parts)
    Resource(const Resource& other);
    
    // Assignment operator (Items 10, 11)
    // Item 10: Returns reference to *this
    // Item 11: Handles self-assignment safely
    Resource& operator=(const Resource& rhs);
    
    // Destructor
    virtual ~Resource();
    
    // Display resource information
    virtual void display() const;
    
    // Getter
    const char* getName() const { return name; }
    
protected:
    char* name;           // Dynamically allocated resource
    time_t creationTime;  // Additional data member
    
private:
    void logOperation(const char* operation) const;
};

#endif // RESOURCE_H

