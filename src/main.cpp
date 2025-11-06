#include "Person.hpp"
#include <vector>
#include <utility>
#include <iostream>

void logPersonSnapshot(Person personCopy) {
    std::cout << "\n  [Funcția Log] --- Început Logare ---\n";
    std::cout << "  [Funcția Log] Am primit o COPIE (Deep Copy) pentru logare:\n";
    personCopy.print();
    std::cout << "  [Funcția Log] --- Sfârșit Logare (copia va fi distrusa) ---\n";
}

Person registerNewUser() {
    std::cout << "\n  [Funcția Factory] --- Înregistrare Utilizator Nou ---\n";
    Person newUser("Mihai", "Fulger");
    newUser.print();
    std::cout << "  [Funcția Factory] Se returnează noul utilizator...\n";
    return newUser;
}


int main() {
    std::cout << "============================================\n";
    std::cout << "  DEMO Cazuri Reale: Copy vs. Move\n";
    std::cout << "============================================\n";

    Person ana("Ana", "Rex");
    std::cout << "  [Main] Obiectul original 'ana' a fost creat:\n";
    ana.print();
    
    
    std::cout << "\n\n### 1. Testare Copy Constructor (Logare Sigura) ###\n";
    std::cout << "  [Main] Se trimite 'ana' la funcția de logare (prin valoare)...\n";
    
    logPersonSnapshot(ana); 
    
    std::cout << "\n  [Main] Ne-am întors din funcția de logare.\n";
    std::cout << "  [Main] Obiectul original 'ana' este INTACT (demonstrează Deep Copy):\n";
    ana.print(); 


    std::cout << "\n\n### 2. Testare Move Constructor (Funcție Factory) ###\n";
    std::cout << "  [Main] Se apelează funcția factory 'registerNewUser()'...\n";

    Person mihai = registerNewUser(); 
    
    std::cout << "\n  [Main] Ne-am întors din funcția factory.\n";
    std::cout << "  [Main] Obiectul 'mihai' a fost creat prin mutare (eficient):\n";
    mihai.print();


    std::cout << "\n\n### 3. Testare Move Constructor (Transfer de Proprietate) ###\n";
    
    std::vector<Person> registruPersoane;
    
    Person ion("Ion", "Max");
    std::cout << "  [Main] Creat 'ion' local:\n";
    ion.print();

    std::cout << "\n  [Main] Se transferă proprietatea lui 'ion' către vector...\n";
    
    registruPersoane.push_back(std::move(ion));

    std::cout << "\n  [Main] După transfer (mutare):\n";
    std::cout << "  [Main] Obiectul din vector (noul proprietar):\n";
    registruPersoane[0].print();
    
    std::cout << "  [Main] Obiectul original 'ion' este acum gol (și-a pierdut animalul):\n";
    ion.print(); 

    
    std::cout << "\n\n============================================\n";
    std::cout << "  SFARSIT PROGRAM. Se curăță memoria.\n";
    std::cout << "============================================\n";
    return 0;
}