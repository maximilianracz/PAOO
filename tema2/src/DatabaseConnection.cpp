#include "DatabaseConnection.h"

int DatabaseConnection::nextConnectionId = 1000;

DatabaseConnection::DatabaseConnection(const char* host, int port, const char* dbName)
    : host(nullptr), port(port), dbName(nullptr), connected(false),
      connectionTime(std::time(nullptr)), connectionId(nextConnectionId++) {
    
    logOperation("Constructor");
    
    // Alocăm memorie pentru host
    this->host = duplicateString(host ? host : "localhost");
    
    // Alocăm memorie pentru dbName
    this->dbName = duplicateString(dbName ? dbName : "default_db");
    
    std::cout << "  → Conexiune creată: " << this->host << ":" << port 
              << "/" << this->dbName << " [ID: " << connectionId << "]\n";
}

// Item 12: Copy constructor - TREBUIE să copieze TOATE părțile obiectului
DatabaseConnection::DatabaseConnection(const DatabaseConnection& other)
    : host(nullptr), port(other.port), dbName(nullptr), 
      connected(false),  // Conexiunea nouă nu e activă încă
      connectionTime(std::time(nullptr)),  // Timp nou de creare
      connectionId(nextConnectionId++) {   // ID nou unic
    
    logOperation("Copy Constructor");
    
    // Copiem host-ul
    host = duplicateString(other.host);
    
    // Copiem numele bazei de date
    dbName = duplicateString(other.dbName);
    
    std::cout << "  → Conexiune copiată de la ID " << other.connectionId 
              << " către ID " << connectionId << "\n";
}

// Item 10 & 11: Assignment operator
// Item 10: Returnează referință la *this pentru înlănțuire (a = b = c)
// Item 11: Gestionează self-assignment în siguranță
DatabaseConnection& DatabaseConnection::operator=(const DatabaseConnection& rhs) {
    logOperation("Copy Assignment Operator");
    
    // Item 11: Verificare self-assignment (CRITIC pentru siguranță!)
    if (this == &rhs) {
        std::cout << "    [SELF-ASSIGNMENT DETECTAT! Prevenire corupere date]\n";
        std::cout << "  → Nu se execută copierea pentru a evita ștergerea datelor!\n";
        return *this;  // Item 10: returnează *this
    }
    
    // Abordare exception-safe: alocăm resursele noi ÎNAINTE să ștergem cele vechi
    std::cout << "  → Copiere de la conexiunea " << rhs.connectionId 
              << " la conexiunea " << connectionId << "\n";
    
    char* tempHost = duplicateString(rhs.host);
    char* tempDbName = duplicateString(rhs.dbName);
    
    // Dacă am ajuns aici, alocările au reușit - acum putem șterge resursele vechi
    delete[] host;
    delete[] dbName;
    
    // Asignăm noile valori
    host = tempHost;
    dbName = tempDbName;
    port = rhs.port;
    connected = false;  // Resetăm conexiunea
    connectionTime = std::time(nullptr);
    
    return *this;  // Item 10: returnează referință la *this pentru înlănțuire
}

DatabaseConnection::~DatabaseConnection() {
    logOperation("Destructor");
    
    if (connected) {
        std::cout << "  → Deconectare automată...\n";
        disconnect();
    }
    
    delete[] host;
    delete[] dbName;
    
    std::cout << "  → Conexiune distrusă [ID: " << connectionId << "]\n";
}

void DatabaseConnection::connect() {
    if (!connected) {
        std::cout << "  🔌 Conectare la " << host << ":" << port 
                  << "/" << dbName << "... SUCCES!\n";
        connected = true;
        connectionTime = std::time(nullptr);
    } else {
        std::cout << "  ⚠️  Deja conectat!\n";
    }
}

void DatabaseConnection::disconnect() {
    if (connected) {
        std::cout << "  🔌 Deconectare de la " << host << ":" << port 
                  << "/" << dbName << "... ÎNCHIS!\n";
        connected = false;
    }
}

void DatabaseConnection::display() const {
    std::cout << "┌─ DatabaseConnection [ID: " << connectionId << "] ─────\n";
    std::cout << "│ Host: " << host << ":" << port << "\n";
    std::cout << "│ Database: " << dbName << "\n";
    std::cout << "│ Status: " << (connected ? "🟢 CONECTAT" : "🔴 DECONECTAT") << "\n";
    std::cout << "│ Created: " << connectionTime << "\n";
    std::cout << "└────────────────────────────────────────────\n";
}

void DatabaseConnection::logOperation(const char* operation) const {
    std::cout << "  [DatabaseConnection::" << operation << "] pentru '" 
              << (dbName ? dbName : "null") << "'\n";
}

char* DatabaseConnection::duplicateString(const char* str) {
    if (!str) return nullptr;
    
    char* newStr = new char[strlen(str) + 1];
    strcpy(newStr, str);
    return newStr;
}


