#include "Tablet.h"
#include <iomanip>
#include <ostream>
#include <stdexcept>

Tablet::Tablet(const std::string& b, const std::string& m, double p,
               int perf, double screen, int storage)
    : Electronics(b, m, p, perf), screenInches(screen), storageGB(storage) {
    if (screenInches <= 0 || storageGB <= 0)
        throw std::out_of_range("Диагональ и память планшета должны быть положительными");
}

std::string Tablet::getType() const { return "Планшет"; }

void Tablet::printInfo(std::ostream& out) const {
    out << "Тип: " << getType() << "\nБренд: " << brand
        << "\nМодель: " << model << "\nЦена: " << price
        << "\nПроизводительность: " << performance
        << "\nДиагональ: " << screenInches << " дюйма\nПамять: "
        << storageGB << " ГБ\n";
}

void Tablet::save(std::ostream& out) const {
    out << "Tablet " << std::quoted(brand) << ' ' << std::quoted(model) << ' '
        << price << ' ' << performance << ' ' << screenInches << ' ' << storageGB << '\n';
}
