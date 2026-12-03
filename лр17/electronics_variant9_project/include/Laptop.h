#ifndef LAPTOP_H
#define LAPTOP_H

#include "Electronics.h"

class Laptop : public Electronics {
private:
    int ramGB;
    int storageGB;

public:
    Laptop(const std::string& brand, const std::string& model,
           double price, int performance, int ramGB, int storageGB);

    std::string getType() const override;
    void printInfo(std::ostream& out) const override;
    void save(std::ostream& out) const override;
};

#endif
