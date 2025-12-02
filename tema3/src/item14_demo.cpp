#include "Mutex.h"
#include <memory>
#include <iostream>
#include <stdexcept>

// ============================================================================
// ITEM 14: Think carefully about copying behavior in resource-managing classes
// ============================================================================

namespace Item14 {

// ============================================================================
// Strategy 1: PROHIBIT COPYING
// ============================================================================

class LockNoCopy {
private:
    Mutex* mutexPtr;
    
    // C++11 way: delete copy operations
    LockNoCopy(const LockNoCopy&) = delete;
    LockNoCopy& operator=(const LockNoCopy&) = delete;
    
public:
    explicit LockNoCopy(Mutex* pm) : mutexPtr(pm) {
        lock(mutexPtr);
        std::cout << "[LockNoCopy] Created and locked\n";
    }
    
    ~LockNoCopy() {
        unlock(mutexPtr);
        std::cout << "[LockNoCopy] Destroyed and unlocked\n";
    }
};

void demonstrateNoCopy() {
    std::cout << "\n=== STRATEGY 1: PROHIBIT COPYING ===\n";
    std::cout << "Use case: Synchronization primitives (mutexes, locks)\n\n";
    
    Mutex m("CriticalSectionMutex");
    {
        LockNoCopy lock1(&m);
        std::cout << "Performing critical section operations...\n";
        
        // This would NOT compile:
        // LockNoCopy lock2 = lock1; // ERROR: copy constructor deleted
        // LockNoCopy lock3(&m);
        // lock3 = lock1;             // ERROR: copy assignment deleted
        
        std::cout << "End of critical section\n";
    }
    std::cout << "Lock automatically released\n";
}

// ============================================================================
// Strategy 2: REFERENCE COUNTING
// ============================================================================

class LockRefCount {
private:
    std::shared_ptr<Mutex> mutexPtr;
    
public:
    explicit LockRefCount(Mutex* pm) 
        : mutexPtr(pm, unlock) { // Custom deleter: unlock instead of delete
        lock(mutexPtr.get());
        std::cout << "[LockRefCount] Created and locked (ref count: " 
                  << mutexPtr.use_count() << ")\n";
    }
    
    // Compiler-generated copy operations work correctly with shared_ptr
    LockRefCount(const LockRefCount& other) : mutexPtr(other.mutexPtr) {
        std::cout << "[LockRefCount] Copied (ref count: " 
                  << mutexPtr.use_count() << ")\n";
    }
    
    LockRefCount& operator=(const LockRefCount& other) {
        std::cout << "[LockRefCount] Copy assigned\n";
        mutexPtr = other.mutexPtr;
        return *this;
    }
    
    ~LockRefCount() {
        std::cout << "[LockRefCount] Destroyed (ref count before destruction: " 
                  << mutexPtr.use_count() << ")\n";
        // When last reference goes away, custom deleter (unlock) is called
    }
    
    int getRefCount() const { return mutexPtr.use_count(); }
};

void demonstrateRefCounting() {
    std::cout << "\n=== STRATEGY 2: REFERENCE COUNTING ===\n";
    std::cout << "Use case: Shared resources with automatic cleanup\n\n";
    
    Mutex m("SharedMutex");
    
    std::cout << "Creating first lock...\n";
    LockRefCount lock1(&m);
    std::cout << "Ref count: " << lock1.getRefCount() << "\n\n";
    
    {
        std::cout << "Creating second lock (copy of first)...\n";
        LockRefCount lock2 = lock1;
        std::cout << "Ref count: " << lock1.getRefCount() << "\n\n";
        
        {
            std::cout << "Creating third lock (copy of first)...\n";
            LockRefCount lock3 = lock1;
            std::cout << "Ref count: " << lock1.getRefCount() << "\n\n";
            
            std::cout << "Inner-most scope ends...\n";
        }
        std::cout << "After inner scope, ref count: " << lock1.getRefCount() << "\n\n";
        
        std::cout << "Middle scope ends...\n";
    }
    std::cout << "After middle scope, ref count: " << lock1.getRefCount() << "\n\n";
    
    std::cout << "Outer scope ends (last reference will unlock)...\n";
}

// ============================================================================
// Strategy 3: DEEP COPY
// ============================================================================

class FileHandle {
    std::string filename;
    std::string* content; // Dynamically allocated content
    
public:
    FileHandle(const std::string& fname, const std::string& data) 
        : filename(fname), content(new std::string(data)) {
        std::cout << "[FileHandle] Opened '" << filename 
                  << "' (content size: " << content->size() << " bytes)\n";
    }
    
    // Copy constructor: performs deep copy
    FileHandle(const FileHandle& other) 
        : filename(other.filename + "_copy"), 
          content(new std::string(*other.content)) {
        std::cout << "[FileHandle] Deep copied '" << other.filename 
                  << "' to '" << filename << "'\n";
    }
    
    // Copy assignment: performs deep copy
    FileHandle& operator=(const FileHandle& other) {
        if (this != &other) {
            std::cout << "[FileHandle] Deep copy assignment from '" 
                      << other.filename << "' to '" << filename << "'\n";
            
            // Clean up old resource
            delete content;
            
            // Copy new resource
            filename = other.filename + "_assigned";
            content = new std::string(*other.content);
        }
        return *this;
    }
    
    ~FileHandle() {
        std::cout << "[FileHandle] Closed '" << filename << "'\n";
        delete content;
    }
    
    void display() const {
        std::cout << "  File: " << filename << ", Content: \"" 
                  << *content << "\"\n";
    }
    
    void modifyContent(const std::string& newData) {
        *content = newData;
        std::cout << "[FileHandle] Modified content of '" << filename << "'\n";
    }
};

void demonstrateDeepCopy() {
    std::cout << "\n=== STRATEGY 3: DEEP COPY ===\n";
    std::cout << "Use case: Independent copies of resources\n\n";
    
    std::cout << "Creating original file handle...\n";
    FileHandle file1("data.txt", "Original content");
    file1.display();
    
    std::cout << "\nCopying file handle (deep copy)...\n";
    FileHandle file2 = file1;
    file2.display();
    
    std::cout << "\nModifying copy's content...\n";
    file2.modifyContent("Modified content in copy");
    
    std::cout << "\nBoth files are independent:\n";
    file1.display();
    file2.display();
    
    std::cout << "\nCreating third file and using copy assignment...\n";
    FileHandle file3("other.txt", "Different content");
    file3 = file1;
    file3.display();
    
    std::cout << "\nAll files going out of scope...\n";
}

// ============================================================================
// Strategy 4: TRANSFER OWNERSHIP
// ============================================================================

class Connection {
    std::string address;
    int connectionId;
    bool active;
    static int nextId;
    
public:
    Connection(const std::string& addr) 
        : address(addr), connectionId(nextId++), active(true) {
        std::cout << "[Connection] Established connection #" << connectionId 
                  << " to " << address << "\n";
    }
    
    ~Connection() {
        if (active) {
            std::cout << "[Connection] Closing connection #" << connectionId 
                      << " to " << address << "\n";
        } else {
            std::cout << "[Connection] Already transferred connection #" 
                      << connectionId << "\n";
        }
    }
    
    // Move constructor (transfer ownership)
    Connection(Connection&& other) noexcept 
        : address(std::move(other.address)), 
          connectionId(other.connectionId),
          active(other.active) {
        other.active = false; // Transfer ownership
        std::cout << "[Connection] Moved connection #" << connectionId << "\n";
    }
    
    // Move assignment (transfer ownership)
    Connection& operator=(Connection&& other) noexcept {
        if (this != &other) {
            // Clean up old resource
            if (active) {
                std::cout << "[Connection] Closing old connection #" 
                          << connectionId << " during move assignment\n";
            }
            
            // Transfer new resource
            address = std::move(other.address);
            connectionId = other.connectionId;
            active = other.active;
            other.active = false;
            
            std::cout << "[Connection] Move assigned connection #" 
                      << connectionId << "\n";
        }
        return *this;
    }
    
    // Delete copy operations (only move allowed)
    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;
    
    bool isActive() const { return active; }
    int getId() const { return connectionId; }
};

int Connection::nextId = 1;

void demonstrateOwnershipTransfer() {
    std::cout << "\n=== STRATEGY 4: TRANSFER OWNERSHIP ===\n";
    std::cout << "Use case: Unique resources (like std::unique_ptr, auto_ptr)\n\n";
    
    std::cout << "Creating connection...\n";
    Connection conn1("192.168.1.100");
    std::cout << "conn1 active: " << (conn1.isActive() ? "YES" : "NO") << "\n\n";
    
    std::cout << "Moving connection (transfer ownership)...\n";
    Connection conn2 = std::move(conn1);
    std::cout << "After move:\n";
    std::cout << "  conn1 active: " << (conn1.isActive() ? "YES" : "NO") << "\n";
    std::cout << "  conn2 active: " << (conn2.isActive() ? "YES" : "NO") << "\n\n";
    
    std::cout << "Creating another connection...\n";
    Connection conn3("10.0.0.1");
    
    std::cout << "\nMove assignment...\n";
    conn3 = std::move(conn2);
    std::cout << "After move assignment:\n";
    std::cout << "  conn2 active: " << (conn2.isActive() ? "YES" : "NO") << "\n";
    std::cout << "  conn3 active: " << (conn3.isActive() ? "YES" : "NO") << "\n\n";
    
    std::cout << "Connections going out of scope...\n";
}

// ============================================================================
// Main demonstration function
// ============================================================================

void runAllExamples() {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════════╗\n";
    std::cout << "║  ITEM 14: THINK CAREFULLY ABOUT COPYING BEHAVIOR IN       ║\n";
    std::cout << "║            RESOURCE-MANAGING CLASSES                       ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════╝\n";
    
    demonstrateNoCopy();
    std::cout << "\n" << std::string(60, '-') << "\n";
    
    demonstrateRefCounting();
    std::cout << "\n" << std::string(60, '-') << "\n";
    
    demonstrateDeepCopy();
    std::cout << "\n" << std::string(60, '-') << "\n";
    
    demonstrateOwnershipTransfer();
    
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "SUMMARY OF COPYING STRATEGIES:\n";
    std::cout << "1. PROHIBIT COPYING: Delete copy operations (mutexes, locks)\n";
    std::cout << "2. REFERENCE COUNTING: Use shared_ptr (shared resources)\n";
    std::cout << "3. DEEP COPY: Clone the underlying resource (independent copies)\n";
    std::cout << "4. TRANSFER OWNERSHIP: Move semantics (unique resources)\n";
    std::cout << std::string(60, '=') << "\n";
}

} // namespace Item14

