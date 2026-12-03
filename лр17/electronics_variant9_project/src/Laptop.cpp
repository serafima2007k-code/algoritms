#include "Laptop.h"
#include <iomanip>
#include <ostream>
#include <stdexcept>

Laptop::Laptop(const std::string& b, const std::string& m, double p,
               int perf, int ram, int storage)
    : Electronics(b, m, p, perf), ramGB(ram), storageGB(storage) {
    if (ramGB <= 0 || storageGB <= 0)
        throw std::out_of_range("ОЗУ и накопитель ноутбука должны быть положительными");
}

std::string Laptop::getType() const { return "Ноутбук"; }

void Laptop::printInfo(std::ostream& out) const {
    out << "Тип: " << getType() << "\nБренд: " << brand
        << "\nМодель: " << model << "\nЦена: " << price
        << "\nПроизводительность: " << performance
        << "\nОЗУ: " << ramGB << " ГБ\nНакопитель: " << storageGB << " ГБ\n";
}

void Laptop::save(std::ostream& out) const {
    out << "Laptop " << std::quoted(brand) << ' ' << std::quoted(model) << ' '
        << price << ' ' << performance << ' ' << ramGB << ' ' << storageGB << '\n';
}
