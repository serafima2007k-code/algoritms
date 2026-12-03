
# UML-диаграмма классов — Лабораторная работа №17, вариант 9

```mermaid
classDiagram
    class Electronics {
        <<abstract>>
        #string brand
        #string model
        #double price
        #int performance
        #validateCommon() void
        +Electronics(brand, model, price, performance)
        +~Electronics()
        +getBrand() string
        +getModel() string
        +getPrice() double
        +getPerformance() int
        +getType() string*
        +printInfo(out) void*
        +save(out) void*
    }

    class Laptop {
        -int ramGB
        -int storageGB
        +Laptop(...)
        +getType() string
        +printInfo(out) void
        +save(out) void
    }

    class Smartphone {
        -double screenInches
        -int storageGB
        +Smartphone(...)
        +getType() string
        +printInfo(out) void
        +save(out) void
    }

    class Tablet {
        -double screenInches
        -int storageGB
        +Tablet(...)
        +getType() string
        +printInfo(out) void
        +save(out) void
    }

    class ElectronicsManager {
        -vector~unique_ptr~Electronics~~ devices
        -ensureNotEmpty() void
        +add(device) void
        +showAll() void
        +removeByModel(model) void
        +sortByPrice() void
        +sortByPerformance() void
        +searchByBrand(brand) void
        +searchByModel(model) void
        +searchByPriceRange(minPrice, maxPrice) void
        +saveToFile(filename) void
        +loadFromFile(filename) void
        +empty() bool
        +size() size_t
    }

    Electronics <|-- Laptop
    Electronics <|-- Smartphone
    Electronics <|-- Tablet
    ElectronicsManager "1" o-- "0..*" Electronics : хранит устройства
```
