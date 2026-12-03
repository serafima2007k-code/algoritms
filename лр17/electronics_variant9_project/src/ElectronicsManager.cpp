#include "ElectronicsManager.h"
#include "Laptop.h"
#include "Smartphone.h"
#include "Tablet.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

void ElectronicsManager::ensureNotEmpty() const {
    if (devices.empty())
        throw std::logic_error("Коллекция пуста: операция невозможна");
}

void ElectronicsManager::add(std::unique_ptr<Electronics> device) {
    if (!device) throw std::invalid_argument("Нельзя добавить пустой объект");
    devices.push_back(std::move(device));
}

void ElectronicsManager::showAll() const {
    ensureNotEmpty();
    std::cout << "\n===== Каталог электроники (" << devices.size() << ") =====\n";
    for (std::size_t i = 0; i < devices.size(); ++i) {
        std::cout << "\n[" << i + 1 << "]\n";
        devices[i]->printInfo(std::cout); // полиморфный вызов
    }
}

void ElectronicsManager::removeByModel(const std::string& model) {
    ensureNotEmpty();
    auto it = std::find_if(devices.begin(), devices.end(),
        [&model](const std::unique_ptr<Electronics>& item) {
            return item->getModel() == model;
        });
    if (it == devices.end())
        throw std::out_of_range("Устройство с моделью \"" + model + "\" не найдено");
    devices.erase(it);
}

void ElectronicsManager::sortByPrice() {
    ensureNotEmpty();
    std::sort(devices.begin(), devices.end(),
        [](const auto& a, const auto& b) { return a->getPrice() < b->getPrice(); });
}

void ElectronicsManager::sortByPerformance() {
    ensureNotEmpty();
    std::sort(devices.begin(), devices.end(),
        [](const auto& a, const auto& b) {
            return a->getPerformance() > b->getPerformance();
        });
}

void ElectronicsManager::searchByBrand(const std::string& brand) const {
    ensureNotEmpty();
    bool found = false;
    for (const auto& item : devices) {
        if (item->getBrand() == brand) {
            item->printInfo(std::cout);
            found = true;
        }
    }
    if (!found) std::cout << "Устройств этого бренда не найдено.\n";
}

void ElectronicsManager::searchByModel(const std::string& model) const {
    ensureNotEmpty();
    auto it = std::find_if(devices.begin(), devices.end(),
        [&model](const std::unique_ptr<Electronics>& item) {
            return item->getModel() == model;
        });
    if (it == devices.end()) {
        std::cout << "Модель не найдена.\n";
        return;
    }
    (*it)->printInfo(std::cout);
}

void ElectronicsManager::searchByPriceRange(double minPrice, double maxPrice) const {
    ensureNotEmpty();
    if (minPrice < 0 || maxPrice < 0 || minPrice > maxPrice)
        throw std::out_of_range("Некорректный диапазон цены");
    bool found = false;
    for (const auto& item : devices) {
        if (item->getPrice() >= minPrice && item->getPrice() <= maxPrice) {
            item->printInfo(std::cout);
            found = true;
        }
    }
    if (!found) std::cout << "В указанном диапазоне устройств нет.\n";
}

void ElectronicsManager::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open())
        throw std::runtime_error("Не удалось открыть файл для записи: " + filename);

    out << devices.size() << '\n';
    for (const auto& item : devices) item->save(out);

    if (!out.good())
        throw std::runtime_error("Ошибка во время записи файла: " + filename);
}

void ElectronicsManager::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open())
        throw std::runtime_error("Не удалось открыть файл для чтения: " + filename);

    std::size_t count = 0;
    if (!(in >> count))
        throw std::runtime_error("Некорректный заголовок файла: " + filename);

    std::vector<std::unique_ptr<Electronics>> loaded;
    for (std::size_t i = 0; i < count; ++i) {
        std::string type, brand, model;
        double price;
        int performance;
        if (!(in >> type >> std::quoted(brand) >> std::quoted(model) >> price >> performance))
            throw std::runtime_error("Повреждённая запись в файле: " + filename);

        if (type == "Laptop") {
            int ram, storage;
            if (!(in >> ram >> storage)) throw std::runtime_error("Некорректные данные ноутбука");
            loaded.push_back(std::make_unique<Laptop>(brand, model, price, performance, ram, storage));
        } else if (type == "Smartphone") {
            double screen;
            int storage;
            if (!(in >> screen >> storage)) throw std::runtime_error("Некорректные данные смартфона");
            loaded.push_back(std::make_unique<Smartphone>(brand, model, price, performance, screen, storage));
        } else if (type == "Tablet") {
            double screen;
            int storage;
            if (!(in >> screen >> storage)) throw std::runtime_error("Некорректные данные планшета");
            loaded.push_back(std::make_unique<Tablet>(brand, model, price, performance, screen, storage));
        } else {
            throw std::runtime_error("Неизвестный тип устройства: " + type);
        }
    }
    devices = std::move(loaded); // заменяем каталог только после успешной загрузки
}

bool ElectronicsManager::empty() const { return devices.empty(); }
std::size_t ElectronicsManager::size() const { return devices.size(); }
