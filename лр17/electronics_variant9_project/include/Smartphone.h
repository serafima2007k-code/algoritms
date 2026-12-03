#ifndef SMARTPHONE_H
#define SMARTPHONE_H

#include "Electronics.h"

class Smartphone : public Electronics {
private:
    double screenInches;
    int storageGB;

public:
    Smartphone(const std::string& brand, const std::string& model,
               double price, int performance, double screenInches, int storageGB);

    std::string getType() const override;
    void printInfo(std::ostream& out) const override;
    void save(std::ostream& out) const override;
};

#endif
