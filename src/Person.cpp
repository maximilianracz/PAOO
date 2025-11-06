#include "Person.hpp" 
#include <iostream>
#include <utility>

Person::Person(const std::string& name, const std::string& petName)
    : personName(name)
{
    pet = new Pet(petName); 
    std::cout << "--> CONSTRUCTOR Person: '" << personName 
              << "' a adoptat un animal. Alocare HEAP.\n";
}

Person::~Person() {
    std::cout << "<-- DESTRUCTOR Person: '" << personName 
              << "' elibereaza animalul. Elibereare HEAP.\n";
    
    if (pet != nullptr) {
        delete pet; 
        pet = nullptr;
    }
}

Person::Person(const Person& other)
    : personName(other.personName) 
{
    if (other.pet) {
        pet = new Pet(*other.pet); 
    } else {
        pet = nullptr;
    }
    
    std::cout << "--> COPY CONSTRUCTOR (Deep Copy): '" << personName 
              << "' a fost clonat. Alocare HEAP NOUA.\n";
}

Person::Person(Person&& other) noexcept
    : personName(std::move(other.personName)), 
      pet(other.pet)                         
{
    std::cout << "--> MOVE CONSTRUCTOR: '" << personName 
              << "' preia animalul. Fara alocare HEAP.\n";
    
    other.pet = nullptr;
}

void Person::print() const {
    std::cout << "  [Persoana] Nume: " << personName;
    if (pet) {
        std::cout << ", detine pe '";
        pet->print();
        std::cout << "' @ Adresa pointer: " << static_cast<const void*>(pet);
    } else {
        std::cout << ", nu (mai) detine un animal.";
    }
    std::cout << "\n";
}