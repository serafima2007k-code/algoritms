
#include "ElectronicsManager.h"
#include "Laptop.h"
#include "Smartphone.h"
#include "Tablet.h"

#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

    void setupConsole() {
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
        system("chcp 65001 > nul");
#endif
    }

    void clearInput() {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
    }

    std::string readText(const std::string& prompt) {
        std::string value;

        std::cout << prompt;
        std::getline(std::cin, value);

        if (value.empty()) {
            throw std::invalid_argument("Строка не должна быть пустой");
        }

        return value;
    }

    double readDouble(const std::string& prompt) {
        double value;

        std::cout << prompt;

        if (!(std::cin >> value)) {
            clearInput();
            throw std::invalid_argument("Ожидалось числовое значение");
        }

        return value;
    }

    int readInt(const std::string& prompt) {
        int value;

        std::cout << prompt;

        if (!(std::cin >> value)) {
            clearInput();
            throw std::invalid_argument("Ожидалось целое число");
        }

        return value;
    }

    void showMenu() {
        std::cout << "\n========== СИСТЕМА УЧЁТА ЭЛЕКТРОНИКИ ==========\n"
            << "1. Добавить ноутбук\n"
            << "2. Добавить смартфон\n"
            << "3. Добавить планшет\n"
            << "4. Показать все устройства\n"
            << "5. Удалить устройство по модели\n"
            << "6. Сортировать по цене (возрастание)\n"
            << "7. Сортировать по производительности (убывание)\n"
            << "8. Найти по бренду\n"
            << "9. Найти по модели\n"
            << "10. Найти по диапазону цены\n"
            << "11. Сохранить в текстовый файл\n"
            << "12. Загрузить из текстового файла\n"
            << "0. Выход\n"
            << "Выберите пункт: ";
    }

} // namespace

int main() {
    setupConsole();

    ElectronicsManager manager;
    bool running = true;

    while (running) {
        showMenu();

        int choice;

        try {
            if (!(std::cin >> choice)) {
                clearInput();
                throw std::invalid_argument(
                    "Пункт меню должен быть числом"
                );
            }

            clearInput();

            switch (choice) {

            case 1: {
                std::string brand = readText("Бренд: ");
                std::string model = readText("Модель: ");
                double price = readDouble("Цена: ");
                int perf = readInt("Производительность (1-100): ");
                int ram = readInt("ОЗУ, ГБ: ");
                int storage = readInt("Накопитель, ГБ: ");

                clearInput();

                manager.add(std::make_unique<Laptop>(
                    brand, model, price, perf, ram, storage
                ));

                std::cout << "Ноутбук добавлен.\n";
                break;
            }

            case 2: {
                std::string brand = readText("Бренд: ");
                std::string model = readText("Модель: ");
                double price = readDouble("Цена: ");
                int perf = readInt("Производительность (1-100): ");
                double screen = readDouble("Диагональ экрана, дюймы: ");
                int storage = readInt("Память, ГБ: ");

                clearInput();

                manager.add(std::make_unique<Smartphone>(
                    brand, model, price, perf, screen, storage
                ));

                std::cout << "Смартфон добавлен.\n";
                break;
            }

            case 3: {
                std::string brand = readText("Бренд: ");
                std::string model = readText("Модель: ");
                double price = readDouble("Цена: ");
                int perf = readInt("Производительность (1-100): ");
                double screen = readDouble("Диагональ экрана, дюймы: ");
                int storage = readInt("Память, ГБ: ");

                clearInput();

                manager.add(std::make_unique<Tablet>(
                    brand, model, price, perf, screen, storage
                ));

                std::cout << "Планшет добавлен.\n";
                break;
            }

            case 4:
                manager.showAll();
                break;

            case 5: {
                std::string model =
                    readText("Введите модель для удаления: ");

                manager.removeByModel(model);

                std::cout << "Устройство удалено.\n";
                break;
            }

            case 6:
                manager.sortByPrice();
                std::cout << "Сортировка по цене выполнена.\n";
                manager.showAll();
                break;

            case 7:
                manager.sortByPerformance();
                std::cout << "Сортировка по производительности выполнена.\n";
                manager.showAll();
                break;

            case 8:
                manager.searchByBrand(
                    readText("Введите бренд: ")
                );
                break;

            case 9:
                manager.searchByModel(
                    readText("Введите модель: ")
                );
                break;

            case 10: {
                double minPrice = readDouble("Минимальная цена: ");
                double maxPrice = readDouble("Максимальная цена: ");

                clearInput();

                manager.searchByPriceRange(minPrice, maxPrice);
                break;
            }

            case 11: {
                std::string filename = readText(
                    "Имя файла для сохранения "
                    "(например, data/electronics.txt): "
                );

                try {
                    manager.saveToFile(filename);
                    std::cout << "Данные успешно сохранены.\n";
                }
                catch (const std::runtime_error& e) {
                    std::cerr << "Ошибка записи: "
                        << e.what() << '\n';
                }

                break;
            }

            case 12: {
                std::string filename =
                    readText("Имя файла для загрузки: ");

                try {
                    manager.loadFromFile(filename);

                    std::cout << "Загружено устройств: "
                        << manager.size() << '\n';
                }
                catch (const std::runtime_error& e) {
                    std::cerr << "Ошибка загрузки: "
                        << e.what()
                        << "\nТекущий каталог не изменён.\n";
                }

                break;
            }

            case 0:
                running = false;
                std::cout << "Работа программы завершена.\n";
                break;

            default:
                throw std::out_of_range(
                    "Такого пункта меню не существует"
                );
            }
        }

        catch (const std::invalid_argument& e) {
            std::cerr << "Ошибка ввода: "
                << e.what() << '\n';
        }

        catch (const std::out_of_range& e) {
            std::cerr << "Ошибка диапазона: "
                << e.what() << '\n';
        }

        catch (const std::logic_error& e) {
            std::cerr << "Операция невозможна: "
                << e.what() << '\n';
        }

        catch (const std::exception& e) {
            std::cerr << "Непредвиденная ошибка: "
                << e.what() << '\n';
        }
    }

    return 0;
}
