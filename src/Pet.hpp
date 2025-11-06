#ifndef PET_HPP
#define PET_HPP

#include <string>
#include <iostream>

class Pet {
private:
    std::string name;

public:
    Pet(const std::string& petName) : name(petName) {
        std::cout << "    -> Pet Constructor: S-a nascut '" << name << "'.\n";
    }

    ~Pet() {
        std::cout << "    <- Pet Destructor: '" << name << "' si-a luat ramas bun.\n";
    }

    Pet(const Pet& other) : name(other.name) {
        std::cout << "    -> Pet Copy Ctor: Se creeaza o CLONA a lui '" << name << "'.\n";
    }

    void print() const {
        std::cout << "numele animalului: " << name;
    }
    
    const std::string& getName() const { return name; }
};

#endif