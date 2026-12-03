#ifndef ELECTRONICS_MANAGER_H
#define ELECTRONICS_MANAGER_H

#include "Electronics.h"
#include <memory>
#include <string>
#include <vector>

class ElectronicsManager {
private:
    std::vector<std::unique_ptr<Electronics>> devices;

    void ensureNotEmpty() const;

public:
    void add(std::unique_ptr<Electronics> device);
    void showAll() const;
    void removeByModel(const std::string& model);

    void sortByPrice();
    void sortByPerformance();

    void searchByBrand(const std::string& brand) const;
    void searchByModel(const std::string& model) const;
    void searchByPriceRange(double minPrice, double maxPrice) const;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    bool empty() const;
    std::size_t size() const;
};

#endif
