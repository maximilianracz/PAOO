#include "AdvancedResource.h"

AdvancedResource::AdvancedResource(const char* name, int priority, double* data, int size)
    : Resource(name),  // Call base class constructor
      priority(priority),
      data(nullptr),
      dataSize(size) {
    
    logOperation("Constructor");
    
    if (data && size > 0) {
        this->data = new double[size];
        for (int i = 0; i < size; ++i) {
            this->data[i] = data[i];
        }
    }
}

// Item 12: Copy constructor MUST invoke base class copy constructor
AdvancedResource::AdvancedResource(const AdvancedResource& other)
    : Resource(other),  // CRITICAL: Invoke base class copy constructor
      priority(other.priority),
      data(nullptr),
      dataSize(other.dataSize) {
    
    logOperation("Copy Constructor");
    
    if (other.data && other.dataSize > 0) {
        data = new double[other.dataSize];
        for (int i = 0; i < other.dataSize; ++i) {
            data[i] = other.data[i];
        }
    }
}

// Item 10, 11, 12: Complete assignment operator implementation
AdvancedResource& AdvancedResource::operator=(const AdvancedResource& rhs) {
    logOperation("Copy Assignment Operator");
    
    // Item 11: Self-assignment check
    if (this == &rhs) {
        std::cout << "  [Self-assignment detected in AdvancedResource!]\n";
        return *this;  // Item 10: return *this
    }
    
    // Item 12: CRITICAL - Assign base class parts!
    Resource::operator=(rhs);
    
    // Exception-safe allocation for derived class members
    double* tempData = nullptr;
    if (rhs.data && rhs.dataSize > 0) {
        tempData = new double[rhs.dataSize];
        for (int i = 0; i < rhs.dataSize; ++i) {
            tempData[i] = rhs.data[i];
        }
    }
    
    delete[] data;
    data = tempData;
    dataSize = rhs.dataSize;
    priority = rhs.priority;
    
    return *this;  // Item 10: Return reference to *this
}

AdvancedResource::~AdvancedResource() {
    logOperation("Destructor");
    delete[] data;
}

void AdvancedResource::display() const {
    std::cout << "AdvancedResource: " << name 
              << ", Priority: " << priority
              << ", Created: " << creationTime
              << ", Data items: " << dataSize;
    
    if (data && dataSize > 0) {
        std::cout << " [";
        for (int i = 0; i < dataSize; ++i) {
            std::cout << data[i];
            if (i < dataSize - 1) std::cout << ", ";
        }
        std::cout << "]";
    }
    std::cout << "\n";
}

void AdvancedResource::logOperation(const char* operation) const {
    std::cout << "  [AdvancedResource::" << operation << " called for '" 
              << name << "']\n";
}

