#ifndef TABLET_H
#define TABLET_H

#include "Electronics.h"

class Tablet : public Electronics {
private:
    double screenInches;
    int storageGB;

public:
    Tablet(const std::string& brand, const std::string& model,
           double price, int performance, double screenInches, int storageGB);

    std::string getType() const override;
    void printInfo(std::ostream& out) const override;
    void save(std::ostream& out) const override;
};

#endif
