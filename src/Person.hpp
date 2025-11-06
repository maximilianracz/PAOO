#ifndef PERSON_HPP
#define PERSON_HPP

#include "Pet.hpp" 
#include <string>

class Person {
private:
    std::string personName;
    Pet* pet; 

public:
    Person(const std::string& name, const std::string& petName);
    ~Person();
    Person(const Person& other);
    Person(Person&& other) noexcept;

    void print() const;
    const Pet* getPet() const { return pet; }
    
    void demo_unsafe_set_pet(Pet* p) {
        pet = p;
    }
};

#endif