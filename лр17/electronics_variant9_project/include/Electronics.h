#ifndef ELECTRONICS_H
#define ELECTRONICS_H

#include <iosfwd>
#include <string>

// Абстрактный базовый класс для всех электронных устройств.
class Electronics {
protected:
    std::string brand;
    std::string model;
    double price;
    int performance;

    void validateCommon() const;

public:
    Electronics(const std::string& brand,
                const std::string& model,
                double price,
                int performance);

    // Виртуальный деструктор обязателен при удалении через указатель на базовый класс.
    virtual ~Electronics() = default;

    std::string getBrand() const;
    std::string getModel() const;
    double getPrice() const;
    int getPerformance() const;

    virtual std::string getType() const = 0;
    virtual void printInfo(std::ostream& out) const = 0;
    virtual void save(std::ostream& out) const = 0;
};

#endif
