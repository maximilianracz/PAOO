#include "SecureDatabaseConnection.h"

SecureDatabaseConnection::SecureDatabaseConnection(const char* host, int port, 
                                                   const char* dbName,
                                                   const char* username,
                                                   const char* password,
                                                   EncryptionType encryption)
    : DatabaseConnection(host, port, dbName),  // Apelăm constructor clasa de bază
      username(nullptr), password(nullptr), encryption(encryption),
      authenticated(false), securityLevel(encryption == TLS_v1_3 ? 10 : (encryption == TLS_v1_2 ? 8 : 5)) {
    
    logOperation("Constructor");
    
    // Alocăm memorie pentru credențiale
    this->username = duplicateString(username ? username : "guest");
    this->password = duplicateString(password ? password : "");
    
    std::cout << "  → Conexiune securizată creată cu " << encryptionTypeToString() 
              << " (Nivel securitate: " << securityLevel << ")\n";
}

// Item 12: Copy constructor TREBUIE să invoce copy constructor-ul clasei de bază!
SecureDatabaseConnection::SecureDatabaseConnection(const SecureDatabaseConnection& other)
    : DatabaseConnection(other),  // ⚠️ CRITIC! Invocăm copy constructor-ul clasei de bază
      username(nullptr), password(nullptr), encryption(other.encryption),
      authenticated(false),  // Nu copiem status-ul de autentificare
      securityLevel(other.securityLevel) {
    
    logOperation("Copy Constructor");
    
    // Copiem credențialele
    username = duplicateString(other.username);
    password = duplicateString(other.password);
    
    std::cout << "  → Conexiune securizată copiată (utilizator: " << username << ")\n";
}

// Item 10, 11, 12: Assignment operator complet
SecureDatabaseConnection& SecureDatabaseConnection::operator=(const SecureDatabaseConnection& rhs) {
    logOperation("Copy Assignment Operator");
    
    // Item 11: Verificare self-assignment
    if (this == &rhs) {
        std::cout << "  ⚠️  [SELF-ASSIGNMENT DETECTAT în SecureDatabaseConnection!]\n";
        return *this;  // Item 10: returnează *thisn  
    }
    
    // Item 12: CRITIC - Trebuie să asignăm și părțile din clasa de bază!
    std::cout << "  → Invocăm operator= al clasei de bază...\n";
    DatabaseConnection::operator=(rhs);
    
    // Abordare exception-safe pentru membrii clasei derivate
    char* tempUsername = duplicateString(rhs.username);
    char* tempPassword = duplicateString(rhs.password);
    
    // Dacă am ajuns aici, alocările au reușit
    delete[] username;
    delete[] password;
    
    username = tempUsername;
    password = tempPassword;
    encryption = rhs.encryption;
    authenticated = false;  // Resetăm autentificarea
    securityLevel = rhs.securityLevel;
    
    std::cout << "  → Asignare completă (inclusiv părți din clasa de bază)\n";
    
    return *this;  // Item 10: returnează referință la *this
}

SecureDatabaseConnection::~SecureDatabaseConnection() {
    logOperation("Destructor");
    
    delete[] username;
    delete[] password;
    
    std::cout << "  → Conexiune securizată distrusă\n";
}

void SecureDatabaseConnection::authenticate() {
    std::cout << "  🔐 Autentificare utilizator '" << username << "'... ";
    // Simulare verificare credențiale
    if (password && strlen(password) > 0) {
        authenticated = true;
        std::cout << "✓ SUCCES!\n";
    } else {
        authenticated = false;
        std::cout << "✗ EȘUAT (parolă invalidă)!\n";
    }
}

void SecureDatabaseConnection::connect() {
    std::cout << "  🔒 Inițiere conexiune securizată (" << encryptionTypeToString() << ")...\n";
    
    // Autentificare înainte de conectare
    authenticate();
    
    if (authenticated) {
        // Apelăm metoda de conectare din clasa de bază
        DatabaseConnection::connect();
        std::cout << "  ✓ Canal securizat stabilit!\n";
    } else {
        std::cout << "  ✗ Conexiune refuzată - autentificare eșuată!\n";
    }
}

void SecureDatabaseConnection::disconnect() {
    if (connected) {
        std::cout << "  🔒 Închidere canal securizat...\n";
        DatabaseConnection::disconnect();
        authenticated = false;
    }
}

void SecureDatabaseConnection::display() const {
    std::cout << "┌─ SecureDatabaseConnection [ID: " << connectionId << "] ──\n";
    std::cout << "│ Host: " << host << ":" << port << "\n";
    std::cout << "│ Database: " << dbName << "\n";
    std::cout << "│ Username: " << username << "\n";
    std::cout << "│ Encryption: " << encryptionTypeToString() << "\n";
    std::cout << "│ Security Level: " << securityLevel << "/10\n";
    std::cout << "│ Status: " << (connected ? "🟢 CONECTAT" : "🔴 DECONECTAT");
    if (connected) {
        std::cout << " | " << (authenticated ? "🔓 AUTENTIFICAT" : "🔐 NU AUTENTIFICAT");
    }
    std::cout << "\n│ Created: " << connectionTime << "\n";
    std::cout << "└────────────────────────────────────────────\n";
}

void SecureDatabaseConnection::logOperation(const char* operation) const {
    std::cout << "  [SecureDatabaseConnection::" << operation << "] pentru '" 
              << (username ? username : "null") << "'\n";
}

char* SecureDatabaseConnection::duplicateString(const char* str) {
    if (!str) return nullptr;
    
    char* newStr = new char[strlen(str) + 1];
    strcpy(newStr, str);
    return newStr;
}

const char* SecureDatabaseConnection::encryptionTypeToString() const {
    switch (encryption) {
        case SSL: return "SSL";
        case TLS_v1_2: return "TLS v1.2";
        case TLS_v1_3: return "TLS v1.3";
        default: return "Unknown";
    }
}



