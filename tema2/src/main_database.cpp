#include "DatabaseConnection.h"
#include "SecureDatabaseConnection.h"
#include <iostream>

void printSeparator(const char* title) {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║ " << title;
    // Padding pentru aliniere
    int titleLen = strlen(title);
    for (int i = titleLen; i < 61; i++) std::cout << " ";
    std::cout << "║\n";
    std::cout << "╚════════════════════════════════════════════════════════════════╝\n";
    std::cout << "\n";
}

void testItem10_Chaining() {
    printSeparator("ITEM 10: Assignment operators return reference to *this");
    std::cout << "Demonstrație: Permite înlănțuirea asignărilor (a = b = c)\n";
    std::cout << "──────────────────────────────────────────────────────────────────\n\n";
    
    DatabaseConnection db1("192.168.1.100", 5432, "production_db");
    DatabaseConnection db2("192.168.1.101", 5432, "staging_db");
    DatabaseConnection db3("localhost", 5432, "development_db");
    
    std::cout << "\n📋 Conexiuni înainte de asignare înlănțuită:\n";
    db1.display();
    db2.display();
    db3.display();
    
    std::cout << "\n⚡ Executăm: db1 = db2 = db3 (asignare înlănțuită)\n";
    std::cout << "────────────────────────────────────────────────\n";
    db1 = db2 = db3;  // Posibil datorită Item 10!
    
    std::cout << "\n✅ Conexiuni după asignare înlănțuită (toate ar trebui să fie 'development_db'):\n";
    db1.display();
    db2.display();
    db3.display();
}

void testItem11_SelfAssignment() {
    printSeparator("ITEM 11: Handle assignment to self in operator=");
    std::cout << "Demonstrație: Self-assignment trebuie gestionat în siguranță\n";
    std::cout << "Fără protecție, 'obj = obj' ar putea corupe datele!\n";
    std::cout << "──────────────────────────────────────────────────────────────────\n\n";
    
    SecureDatabaseConnection secureDb("secure.example.com", 5432, "sensitive_db", 
                                      "admin", "secretPassword123",
                                      SecureDatabaseConnection::TLS_v1_3);
    
    std::cout << "\n📋 Conexiune originală:\n";
    secureDb.display();
    
    std::cout << "\n⚠️  Executăm: secureDb = secureDb (SELF-ASSIGNMENT)\n";
    std::cout << "────────────────────────────────────────────────────────\n";
    secureDb = secureDb;  // Ar putea cauza probleme fără Item 11!
    
    std::cout << "\n✅ Conexiune după self-assignment (ar trebui să fie neschimbată):\n";
    secureDb.display();
    
    std::cout << "\n💡 Notă: Fără verificarea 'if (this == &rhs)', am putea:\n";
    std::cout << "   1. Șterge datele înainte de copiere\n";
    std::cout << "   2. Încerca să copiem din memorie deja eliberată\n";
    std::cout << "   3. Provoca crash sau corupere de date!\n";
}

void testItem12_CopyAllParts() {
    printSeparator("ITEM 12: Copy all parts of an object");
    std::cout << "Demonstrație: Clasele derivate TREBUIE să invoce funcțiile de copiere\n";
    std::cout << "             ale clasei de bază, altfel unele date nu vor fi copiate!\n";
    std::cout << "──────────────────────────────────────────────────────────────────\n\n";
    
    SecureDatabaseConnection original("db.production.com", 5432, "orders_db",
                                      "prod_user", "SuperSecret999",
                                      SecureDatabaseConnection::TLS_v1_3);
    
    SecureDatabaseConnection backup("localhost", 5432, "backup_db",
                                   "backup_user", "BackupPass456",
                                   SecureDatabaseConnection::SSL);
    
    std::cout << "📋 Conexiuni originale:\n";
    std::cout << "\n🔹 Original:\n";
    original.display();
    std::cout << "\n🔹 Backup:\n";
    backup.display();
    
    std::cout << "\n" << std::string(66, '═') << "\n";
    std::cout << "TEST 1: Copy Constructor\n";
    std::cout << std::string(66, '─') << "\n";
    SecureDatabaseConnection copy1(original);
    std::cout << "\n✅ Obiect creat prin copy constructor:\n";
    copy1.display();
    std::cout << "\n💡 Observă: Toate datele (inclusiv din clasa de bază) au fost copiate!\n";
    std::cout << "   - Host, Port, Database (din DatabaseConnection)\n";
    std::cout << "   - Username, Password, Encryption (din SecureDatabaseConnection)\n";
    
    std::cout << "\n" << std::string(66, '═') << "\n";
    std::cout << "TEST 2: Copy Assignment Operator\n";
    std::cout << std::string(66, '─') << "\n";
    backup = original;
    std::cout << "\n✅ Obiect actualizat prin copy assignment:\n";
    backup.display();
    
    std::cout << "\n" << std::string(66, '═') << "\n";
    std::cout << "TEST 3: Self-Assignment în clasa derivată\n";
    std::cout << std::string(66, '─') << "\n";
    copy1 = copy1;
    std::cout << "\n✅ După self-assignment:\n";
    copy1.display();
    
    std::cout << "\n⚠️  CE AR PUTEA MERGE GREȘIT fără Item 12?\n";
    std::cout << "────────────────────────────────────────────\n";
    std::cout << "Dacă SecureDatabaseConnection::operator= NU ar apela\n";
    std::cout << "DatabaseConnection::operator=, atunci:\n";
    std::cout << "  ❌ host, port, dbName ar rămâne necopiate\n";
    std::cout << "  ❌ Obiectul ar avea date inconsistente\n";
    std::cout << "  ❌ Bug-uri greu de depistat în producție!\n";
}

void testRealWorldScenario() {
    printSeparator("SCENARIU REAL: Migrare Bază de Date");
    std::cout << "Demonstrație practică: Clonarea unei conexiuni pentru migrare\n";
    std::cout << "──────────────────────────────────────────────────────────────────\n\n";
    
    std::cout << "📖 Scenariul: Avem o conexiune la baza de date de producție.\n";
    std::cout << "             Vrem să creăm o conexiune identică pentru migrare.\n\n";
    
    SecureDatabaseConnection production("prod-db-master.aws.com", 5432, 
                                       "customer_data",
                                       "prod_admin", "Pr0d_P@ssw0rd!",
                                       SecureDatabaseConnection::TLS_v1_3);
    
    std::cout << "🔹 Conexiunea de producție:\n";
    production.display();
    production.connect();
    
    std::cout << "\n📋 Creăm o clonă pentru migrare (folosind copy constructor):\n";
    std::cout << std::string(66, '─') << "\n";
    SecureDatabaseConnection migration(production);
    
    std::cout << "\n🔹 Conexiunea de migrare (clonă):\n";
    migration.display();
    
    std::cout << "\n✅ SUCCES! Toate proprietățile au fost copiate corect datorită:\n";
    std::cout << "   • Item 10: operator= returnează *this\n";
    std::cout << "   • Item 11: Self-assignment safe\n";
    std::cout << "   • Item 12: Copiază TOATE părțile (bază + derivată)\n";
    
    std::cout << "\n🔌 Conectăm clona pentru migrare:\n";
    std::cout << std::string(66, '─') << "\n";
    migration.connect();
    
    std::cout << "\n🎯 Ambele conexiuni sunt funcționale și independente!\n";
    
    std::cout << "\n🔌 Deconectăm conexiunile:\n";
    std::cout << std::string(66, '─') << "\n";
    production.disconnect();
    migration.disconnect();
}

int main() {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                                                                ║\n";
    std::cout << "║     📚 TEMA 2: Effective C++ Items 10, 11, 12                 ║\n";
    std::cout << "║     🎯 Exemplu Palpabil: Sistem de Conexiuni la Baze de Date  ║\n";
    std::cout << "║                                                                ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════════╝\n";
    
    try {
        testItem10_Chaining();
        
        std::cout << "\n\n";
        testItem11_SelfAssignment();
        
        std::cout << "\n\n";
        testItem12_CopyAllParts();
        
        std::cout << "\n\n";
        testRealWorldScenario();
        
        printSeparator("REZUMAT");
        std::cout << "✅ Item 10: Assignment operators return reference to *this\n";
        std::cout << "   └─ Permite înlănțuirea: db1 = db2 = db3\n\n";
        
        std::cout << "✅ Item 11: Handle assignment to self in operator=\n";
        std::cout << "   └─ Previne coruperea la 'obj = obj'\n\n";
        
        std::cout << "✅ Item 12: Copy all parts of an object\n";
        std::cout << "   └─ Clasele derivate TREBUIE să invoce funcțiile de bază\n\n";
        
        std::cout << "╔════════════════════════════════════════════════════════════════╗\n";
        std::cout << "║                   🎉 Toate testele finalizate!                 ║\n";
        std::cout << "╚════════════════════════════════════════════════════════════════╝\n\n";
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Excepție: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
