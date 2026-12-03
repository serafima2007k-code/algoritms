classDiagram
    %% Интерфейс стратегии
    class PricingStrategy {
        <<interface>>
        +calculatePrice(double basePrice)* double
    }

    class NoDiscount {
        +calculatePrice(double basePrice) double
    }

    class StudentDiscount {
        +calculatePrice(double basePrice) double
    }

    class VIPDiscount {
        +calculatePrice(double basePrice) double
    }

    %% Иерархия билетов
    class Ticket {
        <<abstract>>
        #string movie
        #string hall
        #int row
        #int seat
        #double basePrice
        #shared_ptr~PricingStrategy~ pricing
        +Ticket(string m, string h, int r, int s, double base)
        +virtual ~Ticket()
        +getType()* string
        +getFinalPrice() double
        +setStrategy(shared_ptr~PricingStrategy~ p) void
        +showInfo() void
        +serialize() string
    }

    class StandardTicket {
        +StandardTicket(string m, string h, int r, int s, double base)
        +getType() string
    }

    class StudentTicket {
        +StudentTicket(string m, string h, int r, int s, double base)
        +getType() string
    }

    class VIPTicket {
        +VIPTicket(string m, string h, int r, int s, double base)
        +getType() string
    }

    %% Система управления
    class CinemaSystem {
        -vector~shared_ptr~Ticket~~ tickets
        +addTicket(shared_ptr~Ticket~ t) void
        +showAll() void
        +saveToFile(string filename) void
        +loadFromFile(string filename) void
    }

    %% Отношения наследования
    Ticket <|-- StandardTicket
    Ticket <|-- StudentTicket
    Ticket <|-- VIPTicket

    %% Паттерн Стратегия (реализация)
    PricingStrategy <|.. NoDiscount
    PricingStrategy <|.. StudentDiscount
    PricingStrategy <|.. VIPDiscount

    %% Зависимость (Ticket использует стратегию)
    Ticket --> PricingStrategy : uses

    %% Агрегация (Система хранит билеты)
    CinemaSystem o-- Ticket : contains