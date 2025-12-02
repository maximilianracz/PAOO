#ifndef SECUREDATABASECONNECTION_H
#define SECUREDATABASECONNECTION_H

#include "DatabaseConnection.h"

// Clasă derivată pentru conexiuni securizate (SSL/TLS)
// Demonstrează Item 12: Trebuie să copieze TOATE părțile, inclusiv cele din clasa de bază
class SecureDatabaseConnection : public DatabaseConnection {
public:
    enum EncryptionType {
        SSL,
        TLS_v1_2,
        TLS_v1_3
    };
    
    // Constructor
    SecureDatabaseConnection(const char* host = "localhost", 
                            int port = 5432,
                            const char* dbName = "secure_db",
                            const char* username = "admin",
                            const char* password = "secret",
                            EncryptionType encryption = TLS_v1_3);
    
    // Copy constructor (Item 12 - TREBUIE să invoce copy constructor-ul clasei de bază!)
    SecureDatabaseConnection(const SecureDatabaseConnection& other);
    
    // Assignment operator (Items 10, 11, 12)
    // Item 10: Returnează referință la *this
    // Item 11: Gestionează self-assignment
    // Item 12: TREBUIE să copieze și părțile din clasa de bază!
    SecureDatabaseConnection& operator=(const SecureDatabaseConnection& rhs);
    
    // Destructor
    ~SecureDatabaseConnection() override;
    
    // Override metode
    void connect() override;
    void disconnect() override;
    void display() const override;
    
private:
    char* username;              // Nume utilizator (alocat dinamic)
    char* password;              // Parolă (alocată dinamic)
    EncryptionType encryption;   // Tip encriptare
    bool authenticated;          // Status autentificare
    int securityLevel;           // Nivel securitate
    
    void logOperation(const char* operation) const;
    char* duplicateString(const char* str);
    const char* encryptionTypeToString() const;
    void authenticate();
};

#endif // SECUREDATABASECONNECTION_H



