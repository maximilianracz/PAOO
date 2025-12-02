#ifndef INVESTMENT_H
#define INVESTMENT_H

#include <string>
#include <iostream>

// Base class for investment hierarchy (Item 13 example)
class Investment {
protected:
    std::string name;
    double value;
    
public:
    Investment(const std::string& n, double v) : name(n), value(v) {
        std::cout << "[Resource] Investment '" << name << "' created (value: $" << value << ")\n";
    }
    
    virtual ~Investment() {
        std::cout << "[Resource] Investment '" << name << "' destroyed\n";
    }
    
    virtual void describe() const {
        std::cout << "Investment: " << name << ", Value: $" << value << "\n";
    }
    
    std::string getName() const { return name; }
    double getValue() const { return value; }
};

// Derived classes
class Stock : public Investment {
    std::string ticker;
    
public:
    Stock(const std::string& ticker, double value) 
        : Investment("Stock-" + ticker, value), ticker(ticker) {}
    
    void describe() const override {
        std::cout << "Stock: " << ticker << ", Value: $" << value << "\n";
    }
};

class Bond : public Investment {
    double interestRate;
    
public:
    Bond(const std::string& name, double value, double rate)
        : Investment("Bond-" + name, value), interestRate(rate) {}
    
    void describe() const override {
        std::cout << "Bond: " << name << ", Value: $" << value 
                  << ", Rate: " << interestRate << "%\n";
    }
};

// Factory function - returns raw pointer (caller must delete)
Investment* createInvestment(const std::string& type);

#endif // INVESTMENT_H

