#ifndef MUTEX_H
#define MUTEX_H

#include <iostream>
#include <string>

// Simulated C API for mutex operations (like POSIX mutex)
class Mutex {
    std::string name;
    bool locked;
    int lockCount;
    
public:
    explicit Mutex(const std::string& n) 
        : name(n), locked(false), lockCount(0) {}
    
    std::string getName() const { return name; }
    bool isLocked() const { return locked; }
    int getLockCount() const { return lockCount; }
    
    friend void lock(Mutex* pm);
    friend void unlock(Mutex* pm);
};

// C-style API functions
void lock(Mutex* pm);
void unlock(Mutex* pm);

#endif // MUTEX_H

