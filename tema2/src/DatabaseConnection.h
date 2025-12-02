#ifndef DATABASECONNECTION_H
#define DATABASECONNECTION_H

#include <iostream>
#include <cstring>
#include <ctime>

// Clasa de bază pentru conexiuni la baze de date
// Demonstrează Items 10, 11, 12 din Effective C++
class DatabaseConnection {
public:
    // Constructor
    DatabaseConnection(const char* host = "localhost", int port = 5432, const char* dbName = "default_db");
    
    // Copy constructor (Item 12 - copiază TOATE părțile obiectului)
    DatabaseConnection(const DatabaseConnection& other);
    
    // Assignment operator (Items 10, 11)
    // Item 10: Returnează referință la *this pentru înlănțuire
    // Item 11: Gestionează self-assignment în siguranță
    DatabaseConnection& operator=(const DatabaseConnection& rhs);
    
    // Destructor
    virtual ~DatabaseConnection();
    
    // Simulare conectare/deconectare
    virtual void connect();
    virtual void disconnect();
    virtual void display() const;
    
    // Getters
    const char* getHost() const { return host; }
    int getPort() const { return port; }
    const char* getDbName() const { return dbName; }
    bool isConnected() const { return connected; }
    
protected:
    char* host;              // Host bază de date (alocat dinamic)
    int port;                // Port conexiune
    char* dbName;            // Nume bază de date (alocat dinamic)
    bool connected;          // Status conexiune
    time_t connectionTime;   // Timestamp conexiune
    int connectionId;        // ID unic pentru conexiune
    
    static int nextConnectionId;
    
private:
    void logOperation(const char* operation) const;
    char* duplicateString(const char* str);
};

#endif // DATABASECONNECTION_H



