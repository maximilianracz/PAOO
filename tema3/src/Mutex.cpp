#include "Mutex.h"

void lock(Mutex* pm) {
    if (!pm->locked) {
        pm->locked = true;
        pm->lockCount++;
        std::cout << "[MUTEX] Locked '" << pm->name << "' (lock count: " 
                  << pm->lockCount << ")\n";
    } else {
        std::cout << "[MUTEX] WARNING: '" << pm->name << "' already locked!\n";
    }
}

void unlock(Mutex* pm) {
    if (pm->locked) {
        pm->locked = false;
        std::cout << "[MUTEX] Unlocked '" << pm->name << "'\n";
    } else {
        std::cout << "[MUTEX] WARNING: '" << pm->name << "' not locked!\n";
    }
}

