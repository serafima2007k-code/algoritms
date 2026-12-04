# Лабораторная работа №17  
## Реализация мини-проекта с использованием алгоритмов и структур данных
**Тема:** Реализация мини-проекта с использованием алгоритмов и структур данных  
**Дисциплина:** Алгоритмы и структуры данных  

**Вариант:** 9 (Продвинутый уровень)

**Выполнила:** Студент группы ПИЖ-б-о-25-1, направление подготовки: 09.03.04 «Программная инженерия» Калмазова Серафима Владимировна  

**Проверила:** ассистент кафедры программной инженерии Белик Ангелина Игоревна
*Ставрополь 2026*

---

## Цель работы

1. Завершить разработку проекта, начатого в ЛР №16.
2. Реализовать методы, использующие изученные алгоритмы и структуры данных.
3. Освоить сериализацию (сохранение и загрузку данных в файл).
4. Освоить механизм обработки исключительных ситуаций (`try-catch-throw`).
5. Создать пользовательский интерфейс (меню) для взаимодействия с системой.
6. Защитить разработанный проект.

---

## Теоретическая часть

### 1. Сериализация объектов
**Сериализация** — это процесс преобразования состояния объекта в форму, пригодную для сохранения (в файл) или передачи (по сети). Обратный процесс называется **десериализацией**.

**Зачем нужна сериализация:**
- Сохранение данных: данные программы не теряются после завершения работы.
- Передача по сети: объекты можно отправлять между программами.
- Межпрограммный обмен: разные программы могут обмениваться данными через файлы.

**Способы сериализации в C++:**
| Способ | Описание | Сложность | Читаемость файла |
| :--- | :--- | :--- | :--- |
| Текстовый (CSV, JSON, XML) | Данные записываются в текстовом виде | Средняя | Высокая |
| Бинарный | Данные записываются как в памяти | Низкая | Нет |
| С использованием библиотек (Boost.Serialization, Protobuf, nlohmann/json) | Готовые решения | Высокая | Зависит от библиотеки |

В данной работе используется **текстовая сериализация** (построчный вывод в файл), так как она проста в реализации и обеспечивает высокую читаемость данных.

### 2. Обработка исключительных ситуаций
**Исключение (exception)** — это событие, которое нарушает нормальный ход выполнения программы. Механизм исключений позволяет отделить код обработки ошибок от основного кода программы.

**Основные конструкции:**
- `try` — блок кода, в котором могут возникнуть исключения.
- `throw` — генерация исключения (передача управления обработчику).
- `catch` — блок обработки исключения определённого типа.

**Стандартные классы исключений:**
| Класс исключения | Назначение | Заголовочный файл |
| :--- | :--- | :--- |
| `std::exception` | Базовый класс для всех исключений | `<exception>` |
| `std::runtime_error` | Ошибки времени выполнения | `<stdexcept>` |
| `std::logic_error` | Логические ошибки в программе | `<stdexcept>` |
| `std::out_of_range` | Выход за границы диапазона | `<stdexcept>` |
| `std::invalid_argument` | Некорректный аргумент функции | `<stdexcept>` |
| `std::bad_alloc` | Ошибка выделения памяти | `<new>` |

**Правила использования исключений:**
- Деструкторы не должны выбрасывать исключения.
- Перехватывать исключения следует по ссылке (`const std::exception& e`), чтобы избежать срезки объекта.
- Не использовать исключения для нормального потока управления.
- Всегда обрабатывать возможные исключения (неперехваченное исключение вызывает аварийное завершение).

---

## Ход выполнения лабораторной работы

**Ссылка на Git-репозиторий:** [https://github.com/serafima2007k-code/algoritms.git](https://github.com/serafima2007k-code/algoritms.git)

### Индивидуальное задание (Вариант 9)
**Тема:** Система учёта электроники.  
**Типы объектов:** Ноутбук, Смартфон, Планшет.  
**Критерии сортировки:** Цена, Производительность, Бренд.  
**Критерии поиска:** Модель, Диапазон цен.

**Обязательные требования к проекту:**
1. **Иерархия классов:** базовый абстрактный класс + минимум 2 производных.
2. **Виртуальные методы:** переопределение методов в производных классах.
3. **Контейнер STL:** хранение объектов в `std::vector`.
4. **Сортировка:** коллекции по разным критериям.
5. **Поиск:** по разным критериям.
6. **Сериализация:** сохранение/загрузка в текстовый файл.
7. **Исключения:** обработка ошибок с помощью `try-catch-throw`.
8. **Меню:** консольное меню с выбором действий.

---

## Диаграмма классов UML

В проекте реализована следующая иерархия:
- **`Electronics`** (абстрактный базовый класс)
  - Поля: `brand`, `model`, `price`, `performance`
  - Чисто виртуальные методы: `getType()`, `printInfo()`, `save()`
- **`Laptop`** (наследник `Electronics`)
  - Дополнительные поля: `ramGB`, `storageGB`
- **`Smartphone`** (наследник `Electronics`)
  - Дополнительные поля: `screenInches`, `storageGB`
- **`Tablet`** (наследник `Electronics`)
  - Дополнительные поля: `screenInches`, `storageGB`
- **`ElectronicsManager`** (класс-менеджер)
  - Содержит `std::vector<std::unique_ptr<Electronics>> devices`
  - Методы: добавление, удаление, сортировка, поиск, сериализация.

---

## Листинг программы с комментариями


### `Electronics.h` 
```#ifndef ELECTRONICS_H 
#define ELECTRONICS_H 

#include <iosfwd> 
#include <string> 
// Абстрактный базовый класс для всех электронных устройств.
class Electronics { 
protected: 
    std::string brand; // бренд устройства
    std::string model; // модель устройства.
    double price; // цена 
    int performance; // оценка производительности устройства.

    void validateCommon() const; // Проверяет корректность общих характеристик устройства.

public:
    Electronics(const std::string& brand, const std::string& model,
                double price,
                int performance); оценка производительности устройства.

    // Виртуальный деструктор обязателен при удалении через указатель на базовый класс. 
    virtual ~Electronics() = default; 

    std::string getBrand() const; // Геттер возвращает бренд устройства.
    std::string getModel() const; // Геттер возвращает модель устройства.
    double getPrice() const; // Геттер возвращает цену устройства.
    int getPerformance() const; // Геттер возвращает значение производительности.

    virtual std::string getType() const = 0; 
    virtual void printInfo(std::ostream& out) const = 0; // класс-наследник обязан предоставить собственную реализацию.
    virtual void save(std::ostream& out) const = 0; // класс-наследник обязан предоставить собственную реализацию.
}; 

#endif 

```

### `ElectronicsManager.h`
```cpp
#ifndef ELECTRONICS_MANAGER_H // Защита от повторного включения этого заголовочного файла.
#define ELECTRONICS_MANAGER_H // Определяет макрос защиты заголовочного файла.

#include "Electronics.h" // Подключает заголовочный файл с нужными объявлениями и функциями.
#include <memory> 
#include <string> 
#include <vector> 

class ElectronicsManager {
private: 
    std::vector<std::unique_ptr<Electronics>> devices; // Список всех устройств (умные указатели)
    void ensureNotEmpty() const;                       // Вспомогательная: проверяет, что список не пуст (кидает исключение)

public: 
    void add(std::unique_ptr<Electronics> device);      // Добавить устройство в каталог
    void showAll() const;                               // Показать все устройства

    void removeByModel(const std::string& model);       // Удалить устройство по названию модели

    void sortByPrice();                                 // Отсортировать по цене
    void sortByPerformance();                           // Отсортировать по производительности

    void searchByBrand(const std::string& brand) const; // Найти все устройства бренда
    void searchByModel(const std::string& model) const; // Найти одно устройство по модели
    void searchByPriceRange(double min, double max) const; // Найти устройства в ценовом диапазоне

    void saveToFile(const std::string& filename) const; // Сохранить базу в файл (сериализация)
    void loadFromFile(const std::string& filename);     // Загрузить базу из файла (десериализация)

    bool empty() const;                                 // Проверить, пуст ли список (true/false)
    std::size_t size() const;                           // Узнать количество устройств в списке
};

#endif 

```
### `Laptop.h`
```cpp
#ifndef LAPTOP_H              // Защита от повторного подключения (include guard)
#define LAPTOP_H              // Определяем макрос, чтобы при следующем include код пропустился

#include "Electronics.h"      // Подключаем базовый класс Electronics (он нужен для наследования)

class Laptop : public Electronics {   // Класс Ноутбук наследует базовый Electronics
private:                              // --- Приватные поля (доступны только внутри класса) ---
    int ramGB;                        // Объем ОЗУ (в гигабайтах)
    int storageGB;                    // Объем накопителя (в гигабайтах)

public:                               // --- Открытые методы ---
    // Конструктор: принимает все данные, включая бренд, цену и характеристики
    Laptop(const std::string& brand, const std::string& model,
           double price, int performance, int ramGB, int storageGB);

    std::string getType() const override;                  // Вернуть тип ("Laptop"), переопределяем метод родителя
    void printInfo(std::ostream& out) const override;      // Вывести инфо (бренд, цена и т.д.), переопределяем
    void save(std::ostream& out) const override;           // Сохранить в файл/поток, переопределяем
};

#endif                        // Конец защиты заголовка
```

### `Smartphone.h`
```cpp
#ifndef SMARTPHONE_H                 // Защита от повторного подключения (include guard)
#define SMARTPHONE_H                 // Определяем макрос, чтобы при повторном include код пропустился

#include "Electronics.h"             // Подключаем базовый класс Electronics (нужен для наследования)

class Smartphone : public Electronics {   // Класс Смартфон наследует базовый Electronics
private:                                  // --- Приватные поля (доступны только внутри класса) ---
    double screenInches;                  // Диагональ экрана в дюймах (дробное число, например 6.7)
    int storageGB;                        // Объем встроенной памяти в гигабайтах

public:                                   // --- Открытые методы ---
    // Конструктор: принимает все данные, включая цену и характеристики смартфона
    Smartphone(const std::string& brand, const std::string& model,
               double price, int performance, double screenInches, int storageGB);

    std::string getType() const override;              // Вернуть тип ("Smartphone"), переопределяем метод родителя
    void printInfo(std::ostream& out) const override;  // Вывести информацию об устройстве, переопределяем
    void save(std::ostream& out) const override;       // Сохранить данные в поток/файл, переопределяем
};

#endif                                   
```

### `Tablet.h`
```cpp
#ifndef TABLET_H                      // Защита от повторного подключения (include guard)
#define TABLET_H                      // Определяем макрос, чтобы при повторном include код пропустился

#include "Electronics.h"              // Подключаем базовый класс Electronics (нужен для наследования)

class Tablet : public Electronics {    // Класс Планшет наследует базовый Electronics
private:                              // --- Приватные поля (доступны только внутри класса) ---
    double screenInches;              // Диагональ экрана в дюймах (дробное число, например 10.5)
    int storageGB;                    // Объем встроенной памяти в гигабайтах

public:                               // --- Открытые методы ---
    // Конструктор: принимает все данные, включая цену и характеристики планшета
    Tablet(const std::string& brand, const std::string& model,
           double price, int performance, double screenInches, int storageGB);

    std::string getType() const override;              // Вернуть тип ("Tablet"), переопределяем метод родителя
    void printInfo(std::ostream& out) const override;  // Вывести информацию об устройстве, переопределяем
    void save(std::ostream& out) const override;       // Сохранить данные в поток/файл, переопределяем
};

#endif                               
```

### `Electronic.cpp` 
```cpp
#include "Electronics.h"          // Подключаем заголовочный файл базового класса
#include <stdexcept>              // Подключаем исключения (invalid_argument, out_of_range)

// Конструктор: принимает бренд, модель, цену и производительность
Electronics::Electronics(const std::string& b, const std::string& m, double p, int perf) 
    : brand(b), model(m), price(p), performance(perf) { // Инициализируем поля до тела конструктора
    validateCommon();                                  // Проверяем корректность данных
}

// Приватный метод: проверка данных на валидность
void Electronics::validateCommon() const {
    if (brand.empty()) throw std::invalid_argument("Бренд не может быть пустым");      // Не пустой бренд
    if (model.empty()) throw std::invalid_argument("Модель не может быть пустой");     // Не пустая модель
    if (price <= 0) throw std::out_of_range("Цена должна быть больше нуля");           // Цена > 0
    if (performance < 1 || performance > 100)                                          // Производительность 1..100
        throw std::out_of_range("Производительность должна быть от 1 до 100");
}

// --- Геттеры (просто возвращают значения, ничего не меняют) ---
std::string Electronics::getBrand() const { return brand; }               // Вернуть бренд
std::string Electronics::getModel() const { return model; }               // Вернуть модель
double Electronics::getPrice() const { return price; }                    // Вернуть цену
int Electronics::getPerformance() const { return performance; }           // Вернуть производительность
```

### `ElectronicsManager.cpp` 
```cpp
#include "ElectronicsManager.h"   // Заголовок самого класса
#include "Laptop.h"               // Нужен для создания ноутбуков при загрузке из файла
#include "Smartphone.h"           // Нужен для создания смартфонов
#include "Tablet.h"               // Нужен для создания планшетов

#include <algorithm>              // std::sort, std::find_if
#include <fstream>                // std::ofstream, std::ifstream
#include <iomanip>                // std::quoted
#include <iostream>               // std::cout
#include <stdexcept>              // Исключения (logic_error, invalid_argument, ...)
#include <utility>                // std::move

// Вспомогательная проверка: если каталог пуст — выбрасываем исключение
void ElectronicsManager::ensureNotEmpty() const {
    if (devices.empty())
        throw std::logic_error("Коллекция пуста: операция невозможна");
}

// Добавить устройство
void ElectronicsManager::add(std::unique_ptr<Electronics> device) {
    if (!device) throw std::invalid_argument("Нельзя добавить пустой объект"); // Защита от nullptr
    devices.push_back(std::move(device));  // std::move обязателен: unique_ptr не копируется, только перемещается
}

// Показать всё
void ElectronicsManager::showAll() const {
    ensureNotEmpty();
    std::cout << "\n===== Каталог электроники (" << devices.size() << ") =====\n";
    for (std::size_t i = 0; i < devices.size(); ++i) {
        std::cout << "\n[" << i + 1 << "]\n";
        devices[i]->printInfo(std::cout);  // Полиморфный вызов (у каждого наследника своя версия)
    }
}

// Удалить по модели
void ElectronicsManager::removeByModel(const std::string& model) {
    ensureNotEmpty();
    auto it = std::find_if(devices.begin(), devices.end(),
        [&model](const std::unique_ptr<Electronics>& item) {
            return item->getModel() == model;  // Лямбда ищет совпадение по модели
        });
    if (it == devices.end())
        throw std::out_of_range("Устройство с моделью \"" + model + "\" не найдено");
    devices.erase(it);  // Умный указатель сам освободит объект
}

// Сортировка по цене (по возрастанию)
void ElectronicsManager::sortByPrice() {
    ensureNotEmpty();
    std::sort(devices.begin(), devices.end(),
        [](const auto& a, const auto& b) { return a->getPrice() < b->getPrice(); });
}

// Сортировка по производительности (по убыванию)
void ElectronicsManager::sortByPerformance() {
    ensureNotEmpty();
    std::sort(devices.begin(), devices.end(),
        [](const auto& a, const auto& b) { return a->getPerformance() > b->getPerformance(); });
}

// Поиск по бренду: печатаем все совпадения
void ElectronicsManager::searchByBrand(const std::string& brand) const {
    ensureNotEmpty();
    bool found = false;
    for (const auto& item : devices) {
        if (item->getBrand() == brand) { item->printInfo(std::cout); found = true; }
    }
    if (!found) std::cout << "Устройств этого бренда не найдено.\n";
}

// Поиск по модели: печатаем только первое совпадение
void ElectronicsManager::searchByModel(const std::string& model) const {
    ensureNotEmpty();
    auto it = std::find_if(devices.begin(), devices.end(),
        [&model](const std::unique_ptr<Electronics>& item) { return item->getModel() == model; });
    if (it == devices.end()) { std::cout << "Модель не найдена.\n"; return; }
    (*it)->printInfo(std::cout);
}

// Поиск по диапазону цен
void ElectronicsManager::searchByPriceRange(double minPrice, double maxPrice) const {
    ensureNotEmpty();
    if (minPrice < 0 || maxPrice < 0 || minPrice > maxPrice)
        throw std::out_of_range("Некорректный диапазон цены");
    bool found = false;
    for (const auto& item : devices) {
        if (item->getPrice() >= minPrice && item->getPrice() <= maxPrice) {
            item->printInfo(std::cout); found = true;
        }
    }
    if (!found) std::cout << "В указанном диапазоне устройств нет.\n";
}

// Сохранение каталога в файл
void ElectronicsManager::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open())
        throw std::runtime_error("Не удалось открыть файл для записи: " + filename);
    out << devices.size() << '\n';             // Сначала пишем сколько устройств
    for (const auto& item : devices) item->save(out); // Каждый наследник сам знает, как себя сохранить
    if (!out.good())
        throw std::runtime_error("Ошибка во время записи файла: " + filename);
}

// Загрузка каталога из файла
void ElectronicsManager::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open())
        throw std::runtime_error("Не удалось открыть файл для чтения: " + filename);

    std::size_t count = 0;
    if (!(in >> count)) throw std::runtime_error("Некорректный заголовок файла: " + filename);

    std::vector<std::unique_ptr<Electronics>> loaded; // Пишем во временный буфер
    for (std::size_t i = 0; i < count; ++i) {
        std::string type, brand, model;
        double price;
        int performance;
        // std::quoted — чтобы читать строки с пробелами
        if (!(in >> type >> std::quoted(brand) >> std::quoted(model) >> price >> performance))
            throw std::runtime_error("Повреждённая запись в файле: " + filename);

        if (type == "Laptop") {                      // Создаем нужный класс по типу
            int ram, storage;
            if (!(in >> ram >> storage)) throw std::runtime_error("Некорректные данные ноутбука");
            loaded.push_back(std::make_unique<Laptop>(brand, model, price, performance, ram, storage));
        } else if (type == "Smartphone") {
            double screen; int storage;
            if (!(in >> screen >> storage)) throw std::runtime_error("Некорректные данные смартфона");
            loaded.push_back(std::make_unique<Smartphone>(brand, model, price, performance, screen, storage));
        } else if (type == "Tablet") {
            double screen; int storage;
            if (!(in >> screen >> storage)) throw std::runtime_error("Некорректные данные планшета");
            loaded.push_back(std::make_unique<Tablet>(brand, model, price, performance, screen, storage));
        } else {
            throw std::runtime_error("Неизвестный тип устройства: " + type);
        }
    }
    devices = std::move(loaded);  // Заменяем каталог только после успешной загрузки (сильная гарантия)
}

// Проверка на пустоту
bool ElectronicsManager::empty() const { return devices.empty(); }

// Количество устройств
std::size_t ElectronicsManager::size() const { return devices.size(); }
```

### `Laptop.cpp` 
```cpp
#include "Laptop.h"           // Заголовок самого класса
#include <iomanip>            // std::quoted
#include <ostream>            // std::ostream
#include <stdexcept>          // std::out_of_range

// Конструктор: передаем параметры в родителя (Electronics) и свои поля
Laptop::Laptop(const std::string& b, const std::string& m, double p,
               int perf, int ram, int storage)
    : Electronics(b, m, p, perf),   // Вызываем конструктор базового класса
      ramGB(ram), storageGB(storage) // Инициализируем свои поля
{
    if (ramGB <= 0 || storageGB <= 0)  // Проверяем корректность характеристик
        throw std::out_of_range("ОЗУ и накопитель ноутбука должны быть положительными");
}

// Вернуть тип устройства (нужно для полиморфизма)
std::string Laptop::getType() const { return "Ноутбук"; }

// Вывести информацию о ноутбуке
void Laptop::printInfo(std::ostream& out) const {
    out << "Тип: " << getType() << "\nБренд: " << brand      // brand/model/price/performance — поля родителя (protected)
        << "\nМодель: " << model << "\nЦена: " << price
        << "\nПроизводительность: " << performance
        << "\nОЗУ: " << ramGB << " ГБ\nНакопитель: " << storageGB << " ГБ\n";
}

// Сохранить в файл одну строку с данными ноутбука
void Laptop::save(std::ostream& out) const {
    out << "Laptop " << std::quoted(brand) << ' ' << std::quoted(model) << ' '
        << price << ' ' << performance << ' ' << ramGB << ' ' << storageGB << '\n';
}
```

### `main.cpp` 
```cpp
#include "ElectronicsManager.h"   // Класс-менеджер каталога
#include "Laptop.h"               // Нужен для создания ноутбуков
#include "Smartphone.h"           // Нужен для создания смартфонов
#include "Tablet.h"               // Нужен для создания планшетов

#include <iostream>               // std::cin, std::cout
#include <limits>                 // std::numeric_limits (для очистки ввода)
#include <memory>                 // std::make_unique
#include <stdexcept>              // Исключения
#include <string>                 // std::string
#include <cstdlib>                // system()

#ifdef _WIN32                     // Только на Windows
#include <windows.h>              // SetConsoleCP / SetConsoleOutputCP
#endif

namespace {                       // Анонимное пространство — функции видны только в этом файле

    // Настраиваем кодировку консоли (чтобы русский текст не был "кракозябрами")
    void setupConsole() {
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);       // Вывод в UTF-8
        SetConsoleCP(CP_UTF8);             // Ввод в UTF-8
        system("chcp 65001 > nul");        // То же самое через cmd
#endif
    }

    // Сброс флага ошибки cin и удаление мусора из буфера
    void clearInput() {
        std::cin.clear();                                        // Снимаем флаг ошибки
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Чистим до конца строки
    }

    // Чтение строки с проверкой на пустоту
    std::string readText(const std::string& prompt) {
        std::string value;
        std::cout << prompt;
        std::getline(std::cin, value);           // Читаем всю строку (с пробелами)
        if (value.empty()) throw std::invalid_argument("Строка не должна быть пустой");
        return value;
    }

    // Чтение числа с плавающей точкой
    double readDouble(const std::string& prompt) {
        double value;
        std::cout << prompt;
        if (!(std::cin >> value)) {              // Если ввели не число...
            clearInput();                        // ...чистим поток...
            throw std::invalid_argument("Ожидалось числовое значение"); // ...и бросаем ошибку
        }
        return value;
    }

    // Чтение целого числа
    int readInt(const std::string& prompt) {
        int value;
        std::cout << prompt;
        if (!(std::cin >> value)) {
            clearInput();
            throw std::invalid_argument("Ожидалось целое число");
        }
        return value;
    }

    // Вывод меню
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
    setupConsole();                     // Русский язык в консоли
    ElectronicsManager manager;         // Создаём пустой каталог
    bool running = true;                // Флаг работы программы

    while (running) {                   // Главный цикл
        showMenu();

        int choice;
        try {
            if (!(std::cin >> choice)) { // Если ввели не число...
                clearInput();
                throw std::invalid_argument("Пункт меню должен быть числом");
            }
            clearInput();                // Убираем остаток строки

            switch (choice) {
            case 1: {                    // Добавить ноутбук
                std::string brand = readText("Бренд: ");
                std::string model = readText("Модель: ");
                double price    = readDouble("Цена: ");
                int perf        = readInt("Производительность (1-100): ");
                int ram         = readInt("ОЗУ, ГБ: ");
                int storage     = readInt("Накопитель, ГБ: ");
                clearInput();
                manager.add(std::make_unique<Laptop>(brand, model, price, perf, ram, storage));
                std::cout << "Ноутбук добавлен.\n";
                break;
            }
            case 2: {                    // Добавить смартфон (аналогично)
                std::string brand = readText("Бренд: ");
                std::string model = readText("Модель: ");
                double price    = readDouble("Цена: ");
                int perf        = readInt("Производительность (1-100): ");
                double screen   = readDouble("Диагональ экрана, дюймы: ");
                int storage     = readInt("Память, ГБ: ");
                clearInput();
                manager.add(std::make_unique<Smartphone>(brand, model, price, perf, screen, storage));
                std::cout << "Смартфон добавлен.\n";
                break;
            }
            case 3: {                    // Добавить планшет (аналогично)
                std::string brand = readText("Бренд: ");
                std::string model = readText("Модель: ");
                double price    = readDouble("Цена: ");
                int perf        = readInt("Производительность (1-100): ");
                double screen   = readDouble("Диагональ экрана, дюймы: ");
                int storage     = readInt("Память, ГБ: ");
                clearInput();
                manager.add(std::make_unique<Tablet>(brand, model, price, perf, screen, storage));
                std::cout << "Планшет добавлен.\n";
                break;
            }
            case 4:  manager.showAll(); break;                    // Показать всё
            case 5: {                                             // Удалить по модели
                std::string model = readText("Введите модель для удаления: ");
                manager.removeByModel(model);
                std::cout << "Устройство удалено.\n";
                break;
            }
            case 6:  manager.sortByPrice();        manager.showAll(); break; // Сортировка по цене + показать
            case 7:  manager.sortByPerformance();  manager.showAll(); break; // Сортировка по производительности + показать
            case 8:  manager.searchByBrand(readText("Введите бренд: "));     break; // Поиск по бренду
            case 9:  manager.searchByModel(readText("Введите модель: "));    break; // Поиск по модели
            case 10: {                                                       // Поиск по диапазону цены
                double minPrice = readDouble("Минимальная цена: ");
                double maxPrice = readDouble("Максимальная цена: ");
                clearInput();
                manager.searchByPriceRange(minPrice, maxPrice);
                break;
            }
            case 11: {                                                       // Сохранить в файл
                std::string filename = readText("Имя файла для сохранения (например, data/electronics.txt): ");
                try {
                    manager.saveToFile(filename);
                    std::cout << "Данные успешно сохранены.\n";
                } catch (const std::runtime_error& e) {
                    std::cerr << "Ошибка записи: " << e.what() << '\n';
                }
                break;
            }
            case 12: {                                                       // Загрузить из файла
                std::string filename = readText("Имя файла для загрузки: ");
                try {
                    manager.loadFromFile(filename);
                    std::cout << "Загружено устройств: " << manager.size() << '\n';
                } catch (const std::runtime_error& e) {
                    std::cerr << "Ошибка загрузки: " << e.what()
                              << "\nТекущий каталог не изменён.\n";
                }
                break;
            }
            case 0:
                running = false;
                std::cout << "Работа программы завершена.\n";
                break;
            default:
                throw std::out_of_range("Такого пункта меню не существует");
            }
        }
        catch (const std::invalid_argument& e) { std::cerr << "Ошибка ввода: "        << e.what() << '\n'; }
        catch (const std::out_of_range& e)     { std::cerr << "Ошибка диапазона: "    << e.what() << '\n'; }
        catch (const std::logic_error& e)      { std::cerr << "Операция невозможна: " << e.what() << '\n'; }
        catch (const std::exception& e)        { std::cerr << "Непредвиденная ошибка: " << e.what() << '\n'; }
    }

    return 0;
}
```

### `Smartphone.cpp` 
```cpp
#include "Smartphone.h"       // Заголовок самого класса
#include <iomanip>            // std::quoted (для записи строк с пробелами)
#include <ostream>            // std::ostream
#include <stdexcept>          // std::out_of_range

// Конструктор: передаем общие данные в родителя, свои — инициализируем сами
Smartphone::Smartphone(const std::string& b, const std::string& m, double p,
                       int perf, double screen, int storage)
    : Electronics(b, m, p, perf),       // Вызов конструктора базового класса
      screenInches(screen), storageGB(storage) // Инициализация своих полей
{
    if (screenInches <= 0 || storageGB <= 0) // Проверка корректности характеристик
        throw std::out_of_range("Диагональ и память смартфона должны быть положительными");
}

// Вернуть тип устройства (для полиморфизма)
std::string Smartphone::getType() const { return "Смартфон"; }

// Вывести информацию о смартфоне
void Smartphone::printInfo(std::ostream& out) const {
    out << "Тип: " << getType() << "\nБренд: " << brand   // brand/model/price/performance — поля родителя
        << "\nМодель: " << model << "\nЦена: " << price
        << "\nПроизводительность: " << performance
        << "\nДиагональ: " << screenInches << " дюйма\nПамять: " // Наше собственное поле
        << storageGB << " ГБ\n";
}

// Сохранить в файл одну строку с данными смартфона
void Smartphone::save(std::ostream& out) const {
    out << "Smartphone " << std::quoted(brand) << ' ' << std::quoted(model) << ' '
        << price << ' ' << performance << ' ' << screenInches << ' ' << storageGB << '\n';
}
```

### `Tablet.cpp` 
```cpp
#include "Tablet.h"           // Заголовок самого класса
#include <iomanip>            // std::quoted (для записи строк с пробелами)
#include <ostream>            // std::ostream
#include <stdexcept>          // std::out_of_range

// Конструктор: передаем общие данные в родителя, свои — инициализируем сами
Tablet::Tablet(const std::string& b, const std::string& m, double p,
               int perf, double screen, int storage)
    : Electronics(b, m, p, perf),       // Вызов конструктора базового класса
      screenInches(screen), storageGB(storage) // Инициализация своих полей
{
    if (screenInches <= 0 || storageGB <= 0) // Проверка корректности характеристик
        throw std::out_of_range("Диагональ и память планшета должны быть положительными");
}

// Вернуть тип устройства (для полиморфизма)
std::string Tablet::getType() const { return "Планшет"; }

// Вывести информацию о планшете
void Tablet::printInfo(std::ostream& out) const {
    out << "Тип: " << getType() << "\nБренд: " << brand   // brand/model/price/performance — поля родителя
        << "\nМодель: " << model << "\nЦена: " << price
        << "\nПроизводительность: " << performance
        << "\nДиагональ: " << screenInches << " дюйма\nПамять: " // Наше собственное поле
        << storageGB << " ГБ\n";
}

// Сохранить в файл одну строку с данными планшета
void Tablet::save(std::ostream& out) const {
    out << "Tablet " << std::quoted(brand) << ' ' << std::quoted(model) << ' '
        << price << ' ' << performance << ' ' << screenInches << ' ' << storageGB << '\n';
}
```

### Результат работы программы
![Рисунок 17 – результат программы](images/0.png)


*Рисунок 17 – результат программы*

![Рисунок 18 – результат программы](images/00.png)


*Рисунок 18 – результат программы*

### Диаграмма классов UML

![Рисунок 19 – диаграмма классов UML](images/1.png)


*Рисунок 19 – диаграмма классов UML*


## Анализ использования исключений в проектек
| № | Ситуация | Тип исключения | Место в коде |
| :--- | :--- | :--- | :--- |
| 1 | Ошибка открытия файла при загрузке | `std::runtime_error` | `ElectronicsManager::loadFromFile` |
| 2 | Ошибка записи в файл | `std::runtime_error` | `ElectronicsManager::saveToFile` |
| 3 | Некорректный ввод данных (не число) | `std::invalid_argument` | `Electronics::validateCommon`, `main` (проверка `cin.fail()`) |
| 4 | Некорректный ввод данных (диапазон) | `std::out_of_range` | `Electronics::validateCommon`, `Laptop` (конструктор), `Smartphone`, `Tablet` |
| 5 | Попытка удалить несуществующий элемент | `std::out_of_range` | `ElectronicsManager::removeByModel` |
| 6 | Попытка доступа к пустой коллекции | `std::logic_error` | `ElectronicsManager::ensureNotEmpty` |

- В `main` реализована централизованная обработка исключений с помощью нескольких блоков `catch`, что позволяет корректно реагировать на разные типы ошибок и продолжать работу программы.
- При ошибках ввода (`std::cin.fail()`) выполняется сброс состояния потока (`clear()`) и очистка буфера (`ignore()`), чтобы программа не зацикливалась.

---

## Ответы на контрольные вопросы

**1. Что такое сериализация? Для чего она нужна?**  
Сериализация — это процесс преобразования состояния объекта в форму, пригодную для сохранения (в файл) или передачи (по сети). Она нужна для сохранения данных между запусками программы, передачи объектов по сети и межпрограммного обмена.

**2. Какие способы сериализации в C++ вы знаете?**  
Текстовая (CSV, JSON, XML), бинарная (запись как в памяти), с использованием сторонних библиотек (Boost.Serialization, Protobuf, nlohmann/json).

**3. В чём преимущества и недостатки текстовой сериализации?**  
*Преимущества:* высокая читаемость, простота отладки, независимость от архитектуры.  
*Недостатки:* больший размер файла, более медленная запись/чтение по сравнению с бинарной.

**4. В чём преимущества и недостатки бинарной сериализации?**  
*Преимущества:* компактность, высокая скорость.  
*Недостатки:* плохая читаемость, зависимость от архитектуры (размеры типов, порядок байтов), сложность отладки.

**5. Что такое исключение? Для чего нужен механизм исключений?**  
Исключение — это событие, нарушающее нормальный ход выполнения программы. Механизм исключений позволяет отделить код обработки ошибок от основного кода, передавая управление обработчику при возникновении ошибки.

**6. Какие конструкции используются для работы с исключениями (try, catch, throw)?**  
`try` — блок кода, где может возникнуть исключение; `throw` — генерация исключения; `catch` — блок обработки исключения определённого типа.

**7. В чём разница между `catch (const std::exception& e)` и `catch (...)`?**  
`catch (const std::exception& e)` перехватывает только исключения, производные от `std::exception`, и позволяет получить сообщение через `e.what()`. `catch (...)` перехватывает любые исключения, но не даёт доступа к объекту исключения.

**8. Какие стандартные классы исключений вы знаете?**  
`std::exception`, `std::runtime_error`, `std::logic_error`, `std::out_of_range`, `std::invalid_argument`, `std::bad_alloc`.

**9. Как создать собственный класс исключения?**  
Нужно унаследовать класс от `std::exception` (или его производного) и переопределить метод `what()`:
```cpp
class MyException : public std::exception {
public:
    const char* what() const noexcept override { return "Моя ошибка"; }
};
```

**10. Почему деструкторы не должны выбрасывать исключения?**  
Если исключение выброшено во время раскрутки стека (при обработке другого исключения), вызывается `std::terminate()`, и программа аварийно завершается. Поэтому деструкторы должны быть `noexcept`.

**11. Как обрабатывать ошибки ввода данных пользователем с помощью исключений?**  
Проверять состояние потока (`std::cin.fail()`), при ошибке сбрасывать состояние (`clear()`) и очищать буфер (`ignore()`), затем генерировать `std::invalid_argument` или `std::out_of_range` с пояснением.

**12. Как обрабатывать ошибки при работе с файлами с помощью исключений?**  
Проверять успешность открытия файла (`if (!in)`, `if (!out)`) и генерировать `std::runtime_error` с сообщением. Обрабатывать это исключение в `main` или в вызывающем коде.

**13. Что такое RAII? Как он связан с исключениями?**  
RAII (Resource Acquisition Is Initialization) — идиома, при которой ресурс захватывается в конструкторе объекта и освобождается в деструкторе. При возникновении исключения деструкторы автоматически вызываются при раскрутке стека, что гарантирует освобождение ресурсов (памяти, файлов).

**14. Как обрабатывать ошибки выделения памяти (`std::bad_alloc`)?**  
Перехватывать `std::bad_alloc` в блоке `catch`, выводить сообщение и корректно завершать программу или освобождать ресурсы. В современных программах часто используют умные указатели и контейнеры STL, которые сами управляют памятью.

**15. В каких ситуациях в вашем проекте используются исключения?**  
В проекте исключения используются при: ошибках открытия/записи файла (`std::runtime_error`), некорректном вводе пользователя (`std::invalid_argument`), выходе за допустимый диапазон при установке цены/параметров (`std::out_of_range`), попытке удалить несуществующий товар (`std::out_of_range`), попытке доступа к пустой коллекции (`std::logic_error`).

---

## Выводы

В ходе выполнения лабораторной работы №17:
1. Завершена разработка проекта «Система учёта электроники», начатого в ЛР №16.
2. Реализованы алгоритмы сортировки (`std::sort`) и поиска (`std::find_if`, линейный поиск) с использованием контейнера `std::vector` и умных указателей.
3. Освоена текстовая сериализация: данные сохраняются в файл и загружаются обратно с восстановлением типов объектов.
4. Освоен механизм обработки исключений (`try-catch-throw`): реализованы все обязательные ситуации (ошибки файлов, неверный ввод, выход за границы, пустая коллекция).
5. Создан удобный пользовательский интерфейс (консольное меню) для демонстрации всех возможностей системы.
6. Проект защищён: продемонстрирована работа полиморфизма, сериализации и обработки ошибок.
