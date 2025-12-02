#include "Investment.h"
#include <random>

Investment* createInvestment(const std::string& type) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<> dis(1000.0, 10000.0);
    
    if (type == "stock") {
        return new Stock("AAPL", dis(gen));
    } else if (type == "bond") {
        return new Bond("Treasury", dis(gen), 3.5);
    } else {
        return new Investment("Generic", dis(gen));
    }
}

