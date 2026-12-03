#include "Electronics.h"
#include <stdexcept>

Electronics::Electronics(const std::string& b, const std::string& m, double p, int perf) : brand(b), model(m), price(p), performance(perf) {
    validateCommon();
}

void Electronics::validateCommon() const {
    if (brand.empty()) throw std::invalid_argument("Бренд не может быть пустым");
    if (model.empty()) throw std::invalid_argument("Модель не может быть пустой");
    if (price <= 0) throw std::out_of_range("Цена должна быть больше нуля");
    if (performance < 1 || performance > 100)
        throw std::out_of_range("Производительность должна быть от 1 до 100");
}

std::string Electronics::getBrand() const { return brand; }
std::string Electronics::getModel() const { return model; }
double Electronics::getPrice() const { return price; }
int Electronics::getPerformance() const { return performance; }
