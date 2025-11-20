#include "Resource.h"

Resource::Resource(const char* name) 
    : name(nullptr), creationTime(std::time(nullptr)) {
    
    logOperation("Constructor");
    
    if (name) {
        this->name = new char[strlen(name) + 1];
        strcpy(this->name, name);
    } else {
        this->name = new char[9];
        strcpy(this->name, "Unnamed");
    }
}

// Item 12: Copy constructor - copies ALL parts of the object
Resource::Resource(const Resource& other) 
    : name(nullptr), creationTime(other.creationTime) {
    
    logOperation("Copy Constructor");
    
    if (other.name) {
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);
    }
}

// Item 10 & 11: Assignment operator implementation
// Item 10: Returns reference to *this for chaining (a = b = c)
// Item 11: Handles self-assignment safely using copy-and-swap technique
Resource& Resource::operator=(const Resource& rhs) {
    logOperation("Copy Assignment Operator");
    
    // Item 11: Exception-safe approach (also self-assignment safe)
    if (this != &rhs) {
        char* temp = nullptr;
        if (rhs.name) {
            temp = new char[strlen(rhs.name) + 1];
            strcpy(temp, rhs.name);
        }
        
        delete[] name;
        name = temp;
        creationTime = rhs.creationTime;
    } else {
        std::cout << "  [Self-assignment detected and prevented!]\n";
    }
    
    return *this;  // Item 10: Return reference to *this
}

Resource::~Resource() {
    logOperation("Destructor");
    delete[] name;
}

void Resource::display() const {
    std::cout << "Resource: " << name 
              << ", Created: " << creationTime << "\n";
}

void Resource::logOperation(const char* operation) const {
    std::cout << "  [Resource::" << operation << " called for '" 
              << (name ? name : "null") << "']\n";
}

